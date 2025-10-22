# Type Dictionary Mutation Study

This directory contains a C extension that demonstrates how to bypass Python's immutable type restrictions by directly manipulating the underlying `tp_dict` using CPython's C API.

⚠️ **WARNING**: This is for educational/research purposes only. Do NOT use these techniques in production code as they violate the type system's contracts and can lead to undefined behavior.

## Files

- `test_dict_mutation.c` - The C extension source code
- `test_study.py` - Comprehensive Python test suite
- `Makefile.test` - Build configuration
- `README_STUDY.md` - This documentation

## How to Build and Run

```bash
# Build the extension
make -f Makefile.test

# Run the test suite
./python test_study.py

# Clean up
make -f Makefile.test clean
```

## Technical Overview

### The Key Discovery

Python's immutable type system (`Py_TPFLAGS_IMMUTABLETYPE`) only enforces restrictions at the high-level Python API level. The underlying C API allows direct manipulation of the type's dictionary.

### The Critical Functions

1. **`PyType_GetDict(type)`** - Returns the actual `PyDictObject*` that backs the type's `__dict__`, not the `mappingproxy` that Python exposes.

2. **`PyDict_SetItem(dict, key, value)`** - Directly modifies the dictionary, bypassing all immutability checks.

3. **`PyType_Modified(type)`** - Invalidates the type's method resolution caches and other cached data.

### What Makes This Possible

```c
// Python level: array.array.__dict__ returns a mappingproxy (read-only)
PyObject *python_dict = PyObject_GetAttrString(type, "__dict__");
// python_dict is a mappingproxy - cannot be modified

// C API level: PyType_GetDict returns the actual dictionary
PyObject *real_dict = PyType_GetDict(type);
// real_dict is the actual PyDictObject - can be modified!
```

### The Bypass Mechanism

The immutability check happens in `type_setattro()`:

```c
static int
type_setattro(PyObject *self, PyObject *name, PyObject *value)
{
    PyTypeObject *type = PyTypeObject_CAST(self);
    if (type->tp_flags & Py_TPFLAGS_IMMUTABLETYPE) {
        PyErr_Format(PyExc_TypeError,
            "cannot set %R attribute of immutable type '%s'",
            name, type->tp_name);
        return -1;  // ← This blocks normal attribute setting
    }
    // ... rest of function
}
```

But direct dictionary manipulation bypasses this entirely:

```c
PyObject *dict = PyType_GetDict(type);
PyDict_SetItem(dict, key, value);  // ← This works!
```

## Experimental Results

The tests demonstrate:

1. **Direct mutation works**: We can add attributes and methods to immutable types
2. **Immediate visibility**: Changes are visible to all instances immediately
3. **Cache invalidation**: `PyType_Modified()` properly updates the type system
4. **Python-level restrictions remain**: Normal Python operations still fail as expected

## Code Analysis

### Key C API Functions Used

```c
// Get the real dictionary (not proxy)
PyObject *PyType_GetDict(PyTypeObject *type);

// Standard dictionary operations work on it
int PyDict_SetItem(PyObject *dp, PyObject *key, PyObject *item);
int PyDict_DelItem(PyObject *dp, PyObject *key);
PyObject *PyDict_GetItem(PyObject *dp, PyObject *key);

// Notify type system of changes
void PyType_Modified(PyTypeObject *type);
```

### Type Flag Analysis

The extension shows type flags for different types:

- `array.array`: `0x5720` (includes `Py_TPFLAGS_IMMUTABLETYPE`)
- `list`: `0x2405522` (also immutable - surprising!)
- `int`: `0x1401502` (also immutable)

### Memory Safety Considerations

This technique is dangerous because:

1. **No validation**: No checks for attribute name conflicts or type safety
2. **Cache corruption**: Improper cache invalidation can cause crashes
3. **Thread safety**: No synchronization with other threads
4. **ABI stability**: Relies on internal implementation details

## Educational Value

This study demonstrates:

1. **How Python's type system works internally**
2. **The difference between Python-level and C-level APIs**
3. **How immutability is implemented and enforced**
4. **The importance of API boundaries and contracts**

## Related CPython Source Files

- `Objects/typeobject.c` - Type object implementation
- `Include/cpython/object.h` - Type API declarations
- `Objects/dictobject.c` - Dictionary implementation

## Conclusion

While technically possible, bypassing immutable type restrictions violates the language's design principles and should never be done in production code. This study serves as an educational example of how language restrictions are implemented and the importance of respecting API boundaries.