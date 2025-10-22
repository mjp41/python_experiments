#define PY_SSIZE_T_CLEAN
#include <Python.h>

static PyObject *
mutate_array_dict(PyObject *self, PyObject *args)
{
    printf("=== Testing Direct Type Dictionary Mutation ===\n");
    
    // Import the array module
    PyObject *array_module = PyImport_ImportModule("array");
    if (!array_module) {
        return NULL;
    }
    
    // Get the array.array type object
    PyObject *array_type = PyObject_GetAttrString(array_module, "array");
    Py_DECREF(array_module);
    if (!array_type) {
        return NULL;
    }
    
    if (!PyType_Check(array_type)) {
        Py_DECREF(array_type);
        PyErr_SetString(PyExc_TypeError, "array.array is not a type");
        return NULL;
    }
    
    PyTypeObject *type = (PyTypeObject *)array_type;
    
    printf("Type name: %s\n", type->tp_name);
    printf("Type flags: 0x%lx\n", type->tp_flags);
    printf("Has IMMUTABLETYPE flag: %s\n", 
           (type->tp_flags & Py_TPFLAGS_IMMUTABLETYPE) ? "YES" : "NO");
    
    // Get the direct tp_dict (this is the KEY - it returns the actual dict, not proxy)
    PyObject *dict = PyType_GetDict(type);
    if (!dict) {
        Py_DECREF(array_type);
        return NULL;
    }
    
    printf("Dict object type: %s\n", Py_TYPE(dict)->tp_name);
    printf("Dict is actual PyDictObject: %s\n", PyDict_Check(dict) ? "YES" : "NO");
    
    // Compare with what Python-level __dict__ returns
    PyObject *python_dict = PyObject_GetAttrString(array_type, "__dict__");
    if (python_dict) {
        printf("Python __dict__ type: %s\n", Py_TYPE(python_dict)->tp_name);
        printf("Python __dict__ is mappingproxy: %s\n", 
               strcmp(Py_TYPE(python_dict)->tp_name, "mappingproxy") == 0 ? "YES" : "NO");
        Py_DECREF(python_dict);
    }
    
    // Create test key and value
    PyObject *test_key = PyUnicode_FromString("test_attribute_from_c");
    PyObject *test_value = PyUnicode_FromString("Hello from C API!");
    
    if (!test_key || !test_value) {
        Py_XDECREF(test_key);
        Py_XDECREF(test_value);
        Py_DECREF(dict);
        Py_DECREF(array_type);P
        return NULL;
    }
    
    printf("\n=== Attempting Direct Dictionary Mutation ===\n");
    
    // This is the magic - directly mutating the tp_dict bypasses immutability checks
    int result = PyDict_SetItem(dict, test_key, test_value);
    
    printf("PyDict_SetItem result: %d\n", result);
    if (result == 0) {
        printf("SUCCESS: Direct dict mutation worked!\n");
        
        // Properly notify the type system about the change
        // This invalidates method resolution caches and other cached data
        PyType_Modified(type);
        printf("Called PyType_Modified() to invalidate caches\n");
        
        // Verify the change is visible
        PyObject *retrieved = PyDict_GetItem(dict, test_key);
        if (retrieved) {
            printf("Verification: Retrieved value = '%s'\n", 
                   PyUnicode_AsUTF8(retrieved));
        }
    } else {
        printf("FAILED: Direct dict mutation failed\n");
        if (PyErr_Occurred()) {
            PyErr_Print();
        }
    }
    
    Py_DECREF(test_key);
    Py_DECREF(test_value);
    Py_DECREF(dict);
    Py_DECREF(array_type);
    
    Py_RETURN_NONE;
}

static PyObject *
add_method_to_array(PyObject *self, PyObject *args)
{
    printf("\n=== Adding a Method to Array Type ===\n");
    
    // Import array module and get array type
    PyObject *array_module = PyImport_ImportModule("array");
    if (!array_module) return NULL;
    
    PyObject *array_type = PyObject_GetAttrString(array_module, "array");
    Py_DECREF(array_module);
    if (!array_type) return NULL;
    
    PyTypeObject *type = (PyTypeObject *)array_type;
    PyObject *dict = PyType_GetDict(type);
    if (!dict) {
        Py_DECREF(array_type);
        return NULL;
    }
    
    // Create a simple Python function to add as a method
    const char *func_code = "def custom_method(self):\n    return f'Custom method called on {type(self).__name__} with {len(self)} elements'\n";
    
    PyObject *code_obj = Py_CompileString(func_code, "<C_extension>", Py_file_input);
    if (!code_obj) {
        Py_DECREF(dict);
        Py_DECREF(array_type);
        return NULL;
    }
    
    PyObject *globals = PyDict_New();
    PyObject *locals = PyDict_New();
    
    if (!globals || !locals) {
        Py_XDECREF(globals);
        Py_XDECREF(locals);
        Py_DECREF(code_obj);
        Py_DECREF(dict);
        Py_DECREF(array_type);
        return NULL;
    }
    
    // Execute the function definition
    PyObject *result = PyEval_EvalCode(code_obj, globals, locals);
    if (!result) {
        Py_DECREF(globals);
        Py_DECREF(locals);
        Py_DECREF(code_obj);
        Py_DECREF(dict);
        Py_DECREF(array_type);
        return NULL;
    }
    Py_DECREF(result);
    
    // Get the function from locals
    PyObject *func = PyDict_GetItemString(locals, "custom_method");
    if (!func) {
        printf("Failed to get custom_method from locals\n");
        Py_DECREF(globals);
        Py_DECREF(locals);
        Py_DECREF(code_obj);
        Py_DECREF(dict);
        Py_DECREF(array_type);
        return NULL;
    }
    
    Py_INCREF(func);  // PyDict_GetItemString returns borrowed ref
    
    // Add the method to the type's dictionary
    PyObject *method_name = PyUnicode_FromString("custom_method");
    int set_result = PyDict_SetItem(dict, method_name, func);
    
    if (set_result == 0) {
        printf("SUCCESS: Added custom_method to array type\n");
        PyType_Modified(type);
        printf("Called PyType_Modified()\n");
    } else {
        printf("FAILED: Could not add method\n");
    }
    
    Py_DECREF(method_name);
    Py_DECREF(func);
    Py_DECREF(globals);
    Py_DECREF(locals);
    Py_DECREF(code_obj);
    Py_DECREF(dict);
    Py_DECREF(array_type);
    
    Py_RETURN_NONE;
}

static PyObject *
inspect_type_dict(PyObject *self, PyObject *args)
{
    const char *module_name, *type_name;
    
    if (!PyArg_ParseTuple(args, "ss", &module_name, &type_name)) {
        return NULL;
    }
    
    printf("\n=== Inspecting Type Dictionary ===\n");
    printf("Module: %s, Type: %s\n", module_name, type_name);
    
    PyObject *module = PyImport_ImportModule(module_name);
    if (!module) return NULL;
    
    PyObject *type_obj = PyObject_GetAttrString(module, type_name);
    Py_DECREF(module);
    if (!type_obj) return NULL;
    
    if (!PyType_Check(type_obj)) {
        Py_DECREF(type_obj);
        PyErr_SetString(PyExc_TypeError, "Object is not a type");
        return NULL;
    }
    
    PyTypeObject *type = (PyTypeObject *)type_obj;
    
    printf("Type flags: 0x%lx\n", type->tp_flags);
    printf("Is immutable: %s\n", 
           (type->tp_flags & Py_TPFLAGS_IMMUTABLETYPE) ? "YES" : "NO");
    
    // Get both the direct dict and the Python-level __dict__
    PyObject *direct_dict = PyType_GetDict(type);
    PyObject *python_dict = PyObject_GetAttrString(type_obj, "__dict__");
    
    if (direct_dict && python_dict) {
        printf("Direct dict type: %s\n", Py_TYPE(direct_dict)->tp_name);
        printf("Python __dict__ type: %s\n", Py_TYPE(python_dict)->tp_name);
        printf("Are they the same object: %s\n", 
               (direct_dict == python_dict) ? "YES" : "NO");
        
        Py_ssize_t size = PyDict_Size(direct_dict);
        printf("Dictionary size: %zd items\n", size);
    }
    
    Py_XDECREF(direct_dict);
    Py_XDECREF(python_dict);
    Py_DECREF(type_obj);
    
    Py_RETURN_NONE;
}

static PyMethodDef test_methods[] = {
    {"mutate_array_dict", mutate_array_dict, METH_NOARGS,
     "Test direct mutation of array type dict"},
    {"add_method_to_array", add_method_to_array, METH_NOARGS,
     "Add a custom method to the array type"},
    {"inspect_type_dict", inspect_type_dict, METH_VARARGS,
     "inspect_type_dict(module_name, type_name) - Inspect a type's dictionary"},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef test_module = {
    PyModuleDef_HEAD_INIT,
    "test_dict_mutation",
    "Test module for direct type dictionary mutation\n\n"
    "This module demonstrates how to bypass Python's immutable type\n"
    "restrictions by directly manipulating the underlying tp_dict\n"
    "using the C API. This is educational/research code and should\n"
    "NOT be used in production as it violates type system contracts.",
    -1,
    test_methods
};

PyMODINIT_FUNC
PyInit_test_dict_mutation(void)
{
    return PyModule_Create(&test_module);
}