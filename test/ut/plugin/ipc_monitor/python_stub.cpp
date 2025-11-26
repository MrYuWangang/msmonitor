// python_stubs.cc
extern "C" {

// ---------- 对象、类型、异常 ----------
void* _Py_TrueStruct = nullptr;
void* _Py_FalseStruct = nullptr;
void* _Py_NoneStruct = nullptr;
void* _Py_NotImplementedStruct = nullptr;
void* PyExc_ValueError = nullptr;
void* PyExc_IndexError = nullptr;
void* PyExc_MemoryError = nullptr;
void* PyExc_OverflowError = nullptr;
void* PyExc_RuntimeError = nullptr;
void* PyExc_SystemError = nullptr;
void* PyExc_TypeError = nullptr;
void* PyExc_ImportError = nullptr;
void* PyInstanceMethod_Type = nullptr;
void* PyType_Type = nullptr;
void* PyBaseObject_Type = nullptr;
void* PyByteArray_Type = nullptr;
void* PyCFunction_Type = nullptr;
void* PyFloat_Type = nullptr;
void* PyDict_Type = nullptr;
void* PyProperty_Type = nullptr;
void* PyCapsule_Type = nullptr;

// ---------- 基本 API ----------
void* PyTuple_SetItem(...) { return nullptr; }
void* PyTuple_New(...) { return nullptr; }
void* PyTuple_Size(...) { return 0; }
void* PyTuple_GetItem(...) { return nullptr; }


void* PyByteArray_Size(...) { return 0; }
void* PyByteArray_AsString(...) { return nullptr; }

long PyLong_AsLong(...) { return 0; }
void* PyNumber_Long(...) { return nullptr; }
int PyNumber_Check(...) { return 0; }

void* PyObject_Repr(...) { return nullptr; }
void* PyObject_Str(...) { return nullptr; }
void* PyObject_GetAttrString(...) { return nullptr; }
int PyObject_HasAttrString(...) { return 0; }
int PyObject_IsInstance(...) { return 0; }
void PyObject_SetItem(...) {}
void PyObject_ClearWeakRefs(...) {}
void PyObject_GC_UnTrack(...) {}
void _Py_Dealloc(...) {}

void* PyUnicode_FromString(...) { return nullptr; }
void* PyUnicode_DecodeUTF8(...) { return nullptr; }
void* PyUnicode_AsUTF8String(...) { return nullptr; }
void* PyUnicode_AsEncodedString(...) { return nullptr; }
const char* PyUnicode_AsUTF8AndSize(...) { return ""; }

void* PyBytes_Size(...) { return 0; }
void* PyBytes_AsString(...) { return nullptr; }
void* PyBytes_AsStringAndSize(...) { return nullptr; }

void* PyDict_New(...) { return nullptr; }
void* PyDict_Copy(...) { return nullptr; }
void* PyDict_GetItemWithError(...) { return nullptr; }
int PyDict_Size(...) { return 0; }
int PyDict_Next(...) { return 0; }
int PyDict_DelItemString(...) { return 0; }

void* PyImport_ImportModule(...) { return nullptr; }
int PyModule_AddObject(...) { return -1; }
void* PyModule_Create2(...) { return nullptr; }

void* PyCapsule_New(...) { return nullptr; }
int PyCapsule_SetPointer(...) { return 0; }
int PyCapsule_SetContext(...) { return 0; }
void* PyCapsule_GetPointer(...) { return nullptr; }
void* PyCapsule_GetContext(...) { return nullptr; }
const char* PyCapsule_GetName(...) { return ""; }

void* PyCMethod_New(...) { return nullptr; }
void* PyInstanceMethod_New(...) { return nullptr; }

int PyIndex_Check(...) { return 0; }
int PyType_IsSubtype(...) { return 0; }
int PyType_Ready(...) { return 0; }
void* _PyType_Lookup(...) { return nullptr; }

void** _PyObject_GetDictPtr(...) { return nullptr; }
int PyObject_SetAttrString(...) { return -1; }
void* PyEval_GetBuiltins() { return nullptr; }

// ---------- 异常 ----------
void PyErr_SetString(...) {}
void PyErr_Format(...) {}
void PyErr_Clear(...) {}
int PyErr_Occurred() { return 0; }
void PyErr_Fetch(...) {}
void PyErr_Restore(...) {}
void PyErr_NormalizeException(...) {}
void PyErr_WriteUnraisable(...) {}

void PyException_SetTraceback(...) {}
void PyException_SetContext(...) {}
void PyException_SetCause(...) {}

// ---------- GIL / 线程 ----------
void PyEval_AcquireThread(...) {}
void* PyEval_SaveThread() { return nullptr; }
void* PyThreadState_Get() { return nullptr; }
void* PyThreadState_New(...) { return nullptr; }
void PyThreadState_Clear(...) {}
void PyThreadState_DeleteCurrent() {}
void* _PyThreadState_UncheckedGet() { return nullptr; }

void* PyGILState_GetThisThreadState() { return nullptr; }
void PyGILState_Release(...) {}
int PyGILState_Ensure() { return 0; }

void* PyThread_tss_alloc() { return nullptr; }
int PyThread_tss_create(...) { return 0; }
void* PyThread_tss_get(...) { return nullptr; }
int PyThread_tss_set(...) { return 0; }

// ---------- 帧 / 回溯 ----------
void* PyFrame_GetBack(...) { return nullptr; }
void* PyFrame_GetCode(...) { return nullptr; }
int PyFrame_GetLineNumber(...) { return 0; }

// ---------- 调用 ----------
void* PyObject_CallObject(...) { return nullptr; }
void* PyObject_CallFunctionObjArgs(...) { return nullptr; }

// ---------- 弱引用 ----------
void* PyWeakref_NewRef(...) { return nullptr; }

// ---------- 内存 ----------
void PyMem_Free(...) {}
void* PyMem_Calloc(...) { return nullptr; }

// ---------- 其他 ----------
const char* Py_GetVersion() { return "3.9.0 (stub)"; }

// ---------- libunwind aarch64 ----------
int _ULaarch64_init_local(...) { return 0; }
int _ULaarch64_get_reg(...) { return 0; }
int _ULaarch64_step(...) { return 0; }

}   // extern "C"
