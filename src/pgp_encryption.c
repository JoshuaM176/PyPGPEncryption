#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <structmember.h>
#include <stddef.h>
#include <stdio.h>
#if PY_MINOR_VERSION < 10
    #define Py_IsNone(x) Py_Is((x), Py_None) // Define these so that we can use them on older versions
    #define Py_Is(x,y) ((x) == (y))
    static inline PyObject* Py_NewRef(PyObject *obj) {
        Py_INCREF(obj);
        return obj;
    }
#endif
// - - - - - PGPFile - - - - - //

typedef struct {
	PyObject_HEAD
	FILE* file;
	FILE* keyfile;
	char* mode;
	char* passphrase;
	char* buffer;
} PGPFile;

static PyTypeObject PGPFileType;

// Initalization and Deallocation

static void
PGPFile_dealloc(PyObject *op)
{
    PGPFile* self = (PGPFile*)op;
	fclose(self->file);
	fclose(self->keyfile);
	free(self->passphrase);
	free(self->buffer);
    Py_TYPE(self)->tp_free(self);
}

static PyObject *
PGPFile_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    PGPFile *self;
    self = (PGPFile*) type->tp_alloc(type, 0);
}

static int
PGPFile_init(PyObject* op, PyObject *args, PyObject* kwds)
{
	PGPFile* self = (PGPFile*)op;
	char* kwlist[] = {"file", "keyfile", "mode", "passphrase", "buffer_size", NULL};
	const char* filepath; const char* keyfile; PyObject* mode; const char* passphrase; const size_t buffer_size;
	if(!PyArg_ParseTupleAndKeywords(args, kwds, "ccU|ci", kwlist);){return NULL;}
	self->file = fopen(filepath,mode);
	self->keyfile = fopen(keypath,"rb");
	self->buffer = (char*)malloc(buffer_size);
    return 0;
}


