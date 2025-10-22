#!/usr/bin/env python3
"""
Test script for the test_dict_mutation C extension.

This script demonstrates various ways to study and test direct
type dictionary mutation capabilities.
"""

def test_basic_mutation():
    print("="*60)
    print("TEST 1: Basic Dictionary Mutation")
    print("="*60)
    
    import array
    import test_dict_mutation
    
    # Show initial state
    print(f"Before mutation:")
    print(f"hasattr(array.array, 'test_attribute_from_c'): {hasattr(array.array, 'test_attribute_from_c')}")
    
    # Perform the mutation
    test_dict_mutation.mutate_array_dict()
    
    # Show results
    print(f"\nAfter mutation:")
    print(f"hasattr(array.array, 'test_attribute_from_c'): {hasattr(array.array, 'test_attribute_from_c')}")
    if hasattr(array.array, 'test_attribute_from_c'):
        print(f"array.array.test_attribute_from_c = {array.array.test_attribute_from_c!r}")
    
    # Test on instances
    a = array.array('i', [1, 2, 3])
    print(f"Instance access: a.test_attribute_from_c = {getattr(a, 'test_attribute_from_c', 'NOT_FOUND')}")


def test_method_addition():
    print("\n" + "="*60)
    print("TEST 2: Adding Methods to Immutable Types")
    print("="*60)
    
    import array
    import test_dict_mutation
    
    # Add a custom method
    test_dict_mutation.add_method_to_array()
    
    # Test the new method
    try:
        a = array.array('i', [1, 2, 3, 4, 5])
        result = a.custom_method()
        print(f"\nCalling a.custom_method(): {result}")
    except Exception as e:
        print(f"Error calling custom method: {e}")


def test_comparison_with_normal_types():
    print("\n" + "="*60)
    print("TEST 3: Comparing Immutable vs Mutable Types")
    print("="*60)
    
    import test_dict_mutation
    
    # Test with array (immutable)
    print("Testing array.array (immutable type):")
    test_dict_mutation.inspect_type_dict("array", "array")
    
    # Test with a regular class (mutable)
    print("\nTesting builtins.list (mutable type):")
    test_dict_mutation.inspect_type_dict("builtins", "list")
    
    # Test with int (immutable)
    print("\nTesting builtins.int (immutable type):")
    test_dict_mutation.inspect_type_dict("builtins", "int")


def test_persistence():
    print("\n" + "="*60)
    print("TEST 4: Mutation Persistence")
    print("="*60)
    
    import array
    
    # Create instances before and after mutation
    a1 = array.array('i', [1, 2])
    print(f"Instance created before mutation: hasattr(a1, 'test_attribute_from_c') = {hasattr(a1, 'test_attribute_from_c')}")
    
    # The mutation should already be done from previous tests
    a2 = array.array('i', [3, 4])
    print(f"Instance created after mutation: hasattr(a2, 'test_attribute_from_c') = {hasattr(a2, 'test_attribute_from_c')}")
    
    # Both should see the mutation
    print(f"Both instances see the change: {hasattr(a1, 'test_attribute_from_c') and hasattr(a2, 'test_attribute_from_c')}")


def test_error_cases():
    print("\n" + "="*60)
    print("TEST 5: Error Cases and Limitations")
    print("="*60)
    
    import array
    
    # Try normal Python-level mutation (should fail)
    try:
        array.array.python_level_attr = "This should fail"
        print("ERROR: Python-level mutation succeeded (unexpected!)")
    except TypeError as e:
        print(f"Expected error for Python-level mutation: {e}")
    
    # Try direct __dict__ mutation (should fail)
    try:
        array.array.__dict__['direct_dict'] = "This should also fail"
        print("ERROR: Direct __dict__ mutation succeeded (unexpected!)")
    except TypeError as e:
        print(f"Expected error for direct __dict__ mutation: {e}")
    
    # Show that C-level mutation worked
    if hasattr(array.array, 'test_attribute_from_c'):
        print(f"But C-level mutation is still there: {array.array.test_attribute_from_c}")


if __name__ == "__main__":
    print("Type Dictionary Mutation Study")
    print("This demonstrates bypassing Python's immutable type restrictions")
    print("via direct C API manipulation.\n")
    print("WARNING: This is for educational purposes only!")
    print("Do NOT use these techniques in production code.\n")
    
    try:
        test_basic_mutation()
        test_method_addition()
        test_comparison_with_normal_types()
        test_persistence()
        test_error_cases()
        
        print("\n" + "="*60)
        print("STUDY COMPLETE")
        print("="*60)
        print("\nKey Takeaways:")
        print("1. PyType_GetDict() returns the actual dict, not a proxy")
        print("2. Direct PyDict_SetItem() bypasses immutability checks")
        print("3. PyType_Modified() must be called to invalidate caches")
        print("4. This affects ALL instances of the type immediately")
        print("5. This is a violation of the type system's contracts")
        
    except ImportError:
        print("Error: test_dict_mutation module not found.")
        print("Please compile it first with:")
        print("gcc -shared -fPIC -I./Include -I./Include/cpython -I. test_dict_mutation.c -o test_dict_mutation.so")