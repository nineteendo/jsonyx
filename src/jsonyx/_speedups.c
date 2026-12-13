/* JSON speedups */
// TODO(Nice Zombies): Use public unicode writer API

#define FFC_IMPL
#include "ffc.h"
#include "zmij-c.h"
#include <Python.h>
#include <stdatomic.h>
#include <stdbool.h> // bool

#define _Py_EnterRecursiveCall Py_EnterRecursiveCall
#define _Py_LeaveRecursiveCall Py_LeaveRecursiveCall

#ifdef Py_DEBUG
#define Py_ASSERT(cond) assert(cond)
#else
#define Py_ASSERT(cond) do {} while(0)
#endif

#if SIZEOF_VOID_P > 4
#define Py_SEEN_FLAG (1 << 30)
#else
#define Py_SEEN_FLAG (1 << 29)
#endif

#if PY_VERSION_HEX < 0x030F0000
#define PyAnyDict_Check PyDict_Check
#define PyAnyDict_CheckExact PyDict_CheckExact
#endif /* PY_VERSION_HEX < 0x030F0000 */

#if PY_VERSION_HEX < 0x030D0000
#define Py_BEGIN_CRITICAL_SECTION(op) {
#define Py_END_CRITICAL_SECTION() }
#endif /* PY_VERSION_HEX < 0x030D0000 */

#if PY_VERSION_HEX < 0x030C0000
#define _Py_IsImmortal(obj) false
#endif /* PY_VERSION_HEX < 0x030C0000 */

#if PY_VERSION_HEX < 0x030A0000
static inline
PyObject* Py_NewRef(PyObject *obj)
{
    Py_INCREF(obj);
    return obj;
}
#endif /* PY_VERSION_HEX < 0x030A0000 */

#if PY_VERSION_HEX < 0x03090000
#define PyObject_CallOneArg(callable, arg) PyObject_CallFunctionObjArgs(callable, arg, NULL)
#endif /* PY_VERSION_HEX < 0x03090000 */

typedef struct _PyScannerObject {
    PyObject_HEAD
    PyObject *array_hook;
    PyObject *bool_hook;
    PyObject *float_hook;
    PyObject *int_hook;
    PyObject *object_hook;
    PyObject *str_hook;
    int allow_comments;
    int allow_missing_commas;
    int allow_nan_and_infinity;
    int allow_surrogates;
    int allow_trailing_comma;
    int allow_unquoted_keys;
    int cache_keys;
} PyScannerObject;

#define PyScannerObject_CAST(op)    ((PyScannerObject *)(op))

typedef struct _PyEncoderObject {
    PyObject_HEAD
    PyObject *array_types;
    PyObject *bool_types;
    PyObject *hook;
    PyObject *float_formatter;
    PyObject *float_types;
    PyObject *indent;
    PyObject *int_formatter;
    PyObject *int_types;
    PyObject *object_types;
    PyObject *str_types;
    PyObject *end;
    PyObject *item_separator;
    PyObject *key_separator;
    PyObject *long_item_separator;
    PyObject *null_literal;
    PyObject *true_literal;
    PyObject *false_literal;
    PyObject *string_delimiter;
    PyObject *array_start;
    PyObject *array_end;
    PyObject *object_start;
    PyObject *object_end;
    Py_ssize_t max_indent_level;
    int allow_nan_and_infinity;
    int allow_non_str_keys;
    int allow_surrogates;
    int check_circular;
    int ensure_ascii;
    int indent_leaves;
    int quoted_keys;
    int skipkeys;
    int sort_keys;
    int trailing_comma;
} PyEncoderObject;

#define PyEncoderObject_CAST(op)    ((PyEncoderObject *)(op))

/* Forward decls */

static PyObject *
scan_once_unicode(PyScannerObject *s, PyObject *memo, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t idx, Py_ssize_t *next_idx_ptr);
static PyObject *
scanner_new(PyTypeObject *type, PyObject *args, PyObject *kwds);
static void
scanner_dealloc(PyObject *self);
static int
scanner_clear(PyObject *self);
static PyObject *
encoder_new(PyTypeObject *type, PyObject *args, PyObject *kwds);
static void
encoder_dealloc(PyObject *self);
static int
encoder_clear(PyObject *self);
static int
encoder_listencode_sequence(PyEncoderObject *s, PyObject *markers, _PyUnicodeWriter *writer, PyObject *writefunc, int latin1, PyObject *seq, Py_ssize_t indent_level, PyObject *indent_cache);
static int
encoder_listencode_obj(PyEncoderObject *s, PyObject *markers, _PyUnicodeWriter *writer, PyObject *writefunc, int latin1, PyObject *obj, Py_ssize_t indent_level, PyObject *indent_cache);
static int
encoder_listencode_mapping(PyEncoderObject *s, PyObject *markers, _PyUnicodeWriter *writer, PyObject *writefunc, int latin1, PyObject *mapping, Py_ssize_t indent_level, PyObject *indent_cache);
static void
raise_errmsg(const char *msg, PyObject *filename, PyObject *s, Py_ssize_t start, Py_ssize_t end);

static int
_skip_comments(PyScannerObject *s, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t *idx_ptr)
{
    Py_ssize_t idx;
    Py_ssize_t comment_idx;

    idx = *idx_ptr;
    while (idx < len) {
        Py_UCS4 c = PyUnicode_READ(kind, str, idx);
        comment_idx = idx;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            idx++;
            continue;
        } else if (idx + 1 < len && c == '/' && PyUnicode_READ(kind, str, idx + 1) == '/') {
            idx += 2;
            while (idx < len && PyUnicode_READ(kind,str, idx) != '\n' && PyUnicode_READ(kind,str, idx) != '\r') {
                idx++;
            }
        }
        else if (idx + 1 < len && c == '/' && PyUnicode_READ(kind, str, idx + 1) == '*') {
            idx += 2;
            while (1) {
                if (idx + 1 >= len) {
                    if (s->allow_comments) {
                        raise_errmsg("Unterminated comment", filename, pystr, comment_idx, len);
                    }
                    else {
                        raise_errmsg("Comments are not allowed", filename, pystr, comment_idx, len);
                    }
                    return -1;
                }
                if (PyUnicode_READ(kind,str, idx) == '*' &&
                    PyUnicode_READ(kind,str, idx + 1) == '/')
                {
                    break;
                }
                idx++;
            }
            idx += 2;
        }
        else {
            break;
        }
        if (!s->allow_comments) {
            raise_errmsg("Comments are not allowed", filename, pystr, comment_idx, idx);
            return -1;
        }
    }
    *idx_ptr = idx;
    return 0;
}

#define ADD_MULTIPLE(a, n, b) do {                                                \
        if (b > (PY_SSIZE_T_MAX - a) / n) {                                       \
            PyErr_SetString(PyExc_OverflowError, "string is too long to escape"); \
            return NULL;                                                          \
        }                                                                         \
        a += n*b;                                                                 \
    } while (0)

static PyObject *
ascii_escape_unicode(PyEncoderObject *s, PyObject *pystr)
{
    /* Take a PyUnicode pystr and return a new ASCII-only escaped PyUnicode */
    Py_ssize_t i;
    Py_ssize_t n2 = 0, n6 = 0, n12 = 0;
    Py_ssize_t input_chars;
    Py_ssize_t output_size;
    Py_ssize_t chars;
    PyObject *rval;
    const void *input;
    Py_UCS1 *output;
    int kind;

    input_chars = PyUnicode_GET_LENGTH(pystr);
    input = PyUnicode_DATA(pystr);
    kind = PyUnicode_KIND(pystr);

    /* Compute the output size */
    for (i = 0; i < input_chars; i++) {
        Py_UCS4 c = PyUnicode_READ(kind, input, i);
        switch(c) {
        case '\\': case '"': case '\b': case '\f':
        case '\n': case '\r': case '\t':
            n2++;
            break;
        default:
            if (c <= 0x1f || c >= 0x7f) {
                if (c >= 0x10000)
                    n12++;
                else
                    n6++;
            }
        }
    }

    output_size = input_chars;
    ADD_MULTIPLE(output_size, 1, n2);
    ADD_MULTIPLE(output_size, 5, n6);
    ADD_MULTIPLE(output_size, 11, n12);
    if (output_size == input_chars) {
        return Py_NewRef(pystr);
    }

    rval = PyUnicode_New(output_size, 127);
    if (rval == NULL) {
        return NULL;
    }
    output = PyUnicode_1BYTE_DATA(rval);
    chars = 0;
    for (i = 0; i < input_chars; i++) {
        Py_UCS4 c = PyUnicode_READ(kind, input, i);
        switch (c) {
        case '\\': output[chars++] = '\\'; output[chars++] = c; break;
        case '"': output[chars++] = '\\'; output[chars++] = c; break;
        case '\b': output[chars++] = '\\'; output[chars++] = 'b'; break;
        case '\f': output[chars++] = '\\'; output[chars++] = 'f'; break;
        case '\n': output[chars++] = '\\'; output[chars++] = 'n'; break;
        case '\r': output[chars++] = '\\'; output[chars++] = 'r'; break;
        case '\t': output[chars++] = '\\'; output[chars++] = 't'; break;
        default:
            if (c <= 0x1f || c >= 0x7f) {
                if (c >= 0x10000) {
                    /* UTF-16 surrogate pair */
                    Py_UCS4 v = Py_UNICODE_HIGH_SURROGATE(c);
                    output[chars++] = '\\';
                    output[chars++] = 'u';
                    output[chars++] = Py_hexdigits[(v >> 12) & 0xf];
                    output[chars++] = Py_hexdigits[(v >>  8) & 0xf];
                    output[chars++] = Py_hexdigits[(v >>  4) & 0xf];
                    output[chars++] = Py_hexdigits[(v      ) & 0xf];
                    c = Py_UNICODE_LOW_SURROGATE(c);
                }
                else if (0xd800 <= c && c <= 0xdfff && !s->allow_surrogates) {
                    PyErr_SetString(PyExc_ValueError, "Surrogates are not allowed");
                    Py_DECREF(rval);
                    return NULL;
                }
                output[chars++] = '\\';
                output[chars++] = 'u';
                output[chars++] = Py_hexdigits[(c >> 12) & 0xf];
                output[chars++] = Py_hexdigits[(c >>  8) & 0xf];
                output[chars++] = Py_hexdigits[(c >>  4) & 0xf];
                output[chars++] = Py_hexdigits[(c      ) & 0xf];
            }
            else {
                output[chars++] = c;
            }
        }
    }
    Py_ASSERT(_PyUnicode_CheckConsistency(rval, 1));
    return rval;
}

static PyObject *
latin1_escape_unicode(PyEncoderObject *s, PyObject *pystr)
{
    /* Take a PyUnicode pystr and return a new latin1 escaped PyUnicode */
    Py_ssize_t i;
    Py_ssize_t n2 = 0, n3 = 0, n4 = 0, n6 = 0;
    Py_ssize_t input_chars;
    Py_ssize_t output_size;
    Py_ssize_t chars;
    PyObject *rval;
    const void *input;
    Py_UCS1 *output;
    int kind;
    Py_UCS4 maxchar;

    maxchar = PyUnicode_MAX_CHAR_VALUE(pystr);
    input_chars = PyUnicode_GET_LENGTH(pystr);
    input = PyUnicode_DATA(pystr);
    kind = PyUnicode_KIND(pystr);

    /* Compute the output size */
    for (i = 0; i < input_chars; i++) {
        Py_UCS4 c = PyUnicode_READ(kind, input, i);
        switch (c) {
        case '\\': case '"': case '\b': case '\f':
        case '\n': case '\r': case '\t':
            n2++;
            break;
        default:
            if (c >= 0x10000)
                n4++;
            else if (c >= 0x800)
                n3++;
            else if (c >= 0x80)
                n2++;
            else if (c <= 0x1f)
                n6++;
        }
    }

    output_size = input_chars;
    ADD_MULTIPLE(output_size, 1, n2);
    ADD_MULTIPLE(output_size, 2, n3);
    ADD_MULTIPLE(output_size, 3, n4);
    ADD_MULTIPLE(output_size, 5, n6);
    if (output_size == input_chars) {
        return Py_NewRef(pystr);
    }

    rval = PyUnicode_New(output_size, maxchar > 127 ? 255 : 127);
    if (rval == NULL)
        return NULL;

    output = PyUnicode_1BYTE_DATA(rval);
    chars = 0;
    for (i = 0; i < input_chars; i++) {
        Py_UCS4 c = PyUnicode_READ(kind, input, i);
        switch (c) {
        case '\\': output[chars++] = '\\'; output[chars++] = c; break;
        case '"':  output[chars++] = '\\'; output[chars++] = c; break;
        case '\b': output[chars++] = '\\'; output[chars++] = 'b'; break;
        case '\f': output[chars++] = '\\'; output[chars++] = 'f'; break;
        case '\n': output[chars++] = '\\'; output[chars++] = 'n'; break;
        case '\r': output[chars++] = '\\'; output[chars++] = 'r'; break;
        case '\t': output[chars++] = '\\'; output[chars++] = 't'; break;
        default:
            if (c >= 0x10000) {
                output[chars++] = 0xF0 | (c >> 18);
                output[chars++] = 0x80 | ((c >> 12) & 0x3F);
                output[chars++] = 0x80 | ((c >> 6) & 0x3F);
                output[chars++] = 0x80 | (c & 0x3F);
            } else if (0xd800 <= c && c <= 0xdfff && !s->allow_surrogates) {
                PyErr_SetString(PyExc_ValueError, "Surrogates are not allowed");
                Py_DECREF(rval);
                return NULL;
            } else if (c >= 0x800) {
                output[chars++] = 0xE0 | (c >> 12);
                output[chars++] = 0x80 | ((c >> 6) & 0x3F);
                output[chars++] = 0x80 | (c & 0x3F);
            } else if (c >= 0x80) {
                output[chars++] = 0xC0 | (c >> 6);
                output[chars++] = 0x80 | (c & 0x3F);
            } else if (c <= 0x1f) {
                output[chars++] = '\\';
                output[chars++] = 'u';
                output[chars++] = '0';
                output[chars++] = '0';
                output[chars++] = Py_hexdigits[(c >> 4) & 0xf];
                output[chars++] = Py_hexdigits[(c     ) & 0xf];
            } else {
                output[chars++] = c;
            }
        }
    }

    Py_ASSERT(_PyUnicode_CheckConsistency(rval, 1));
    return rval;
}

static PyObject *
escape_unicode(PyObject *pystr)
{
    /* Take a PyUnicode pystr and return a new escaped PyUnicode */
    Py_ssize_t i;
    Py_ssize_t n2 = 0, n6 = 0;
    Py_ssize_t input_chars;
    Py_ssize_t output_size;
    Py_ssize_t chars;
    PyObject *rval;
    const void *input;
    int kind;
    Py_UCS4 maxchar;

    maxchar = PyUnicode_MAX_CHAR_VALUE(pystr);
    input_chars = PyUnicode_GET_LENGTH(pystr);
    input = PyUnicode_DATA(pystr);
    kind = PyUnicode_KIND(pystr);

    /* Compute the output size */
    for (i = 0; i < input_chars; i++) {
        Py_UCS4 c = PyUnicode_READ(kind, input, i);
        switch (c) {
        case '\\': case '"': case '\b': case '\f':
        case '\n': case '\r': case '\t':
            n2++;
            break;
        default:
            if (c <= 0x1f)
                n6++;
        }
    }

    output_size = input_chars;
    ADD_MULTIPLE(output_size, 1, n2);
    ADD_MULTIPLE(output_size, 5, n6);
    if (output_size == input_chars) {
        return Py_NewRef(pystr);
    }

    rval = PyUnicode_New(output_size, maxchar);
    if (rval == NULL)
        return NULL;

    kind = PyUnicode_KIND(rval);

#define ENCODE_OUTPUT do { \
        chars = 0; \
        for (i = 0; i < input_chars; i++) { \
            Py_UCS4 c = PyUnicode_READ(kind, input, i); \
            switch (c) { \
            case '\\': output[chars++] = '\\'; output[chars++] = c; break; \
            case '"':  output[chars++] = '\\'; output[chars++] = c; break; \
            case '\b': output[chars++] = '\\'; output[chars++] = 'b'; break; \
            case '\f': output[chars++] = '\\'; output[chars++] = 'f'; break; \
            case '\n': output[chars++] = '\\'; output[chars++] = 'n'; break; \
            case '\r': output[chars++] = '\\'; output[chars++] = 'r'; break; \
            case '\t': output[chars++] = '\\'; output[chars++] = 't'; break; \
            default: \
                if (c <= 0x1f) { \
                    output[chars++] = '\\'; \
                    output[chars++] = 'u'; \
                    output[chars++] = '0'; \
                    output[chars++] = '0'; \
                    output[chars++] = Py_hexdigits[(c >> 4) & 0xf]; \
                    output[chars++] = Py_hexdigits[(c     ) & 0xf]; \
                } else { \
                    output[chars++] = c; \
                } \
            } \
        } \
    } while (0)

    if (kind == PyUnicode_1BYTE_KIND) {
        Py_UCS1 *output = PyUnicode_1BYTE_DATA(rval);
        ENCODE_OUTPUT;
    } else if (kind == PyUnicode_2BYTE_KIND) {
        Py_UCS2 *output = PyUnicode_2BYTE_DATA(rval);
        ENCODE_OUTPUT;
    } else {
        Py_UCS4 *output = PyUnicode_4BYTE_DATA(rval);
        Py_ASSERT(kind == PyUnicode_4BYTE_KIND);
        ENCODE_OUTPUT;
    }
#undef ENCODE_OUTPUT

    Py_ASSERT(_PyUnicode_CheckConsistency(rval, 1));
    return rval;
}

static void
raise_errmsg(const char *msg, PyObject *filename, PyObject *s, Py_ssize_t start, Py_ssize_t end)
{
    /* Use JSONSyntaxError exception to raise a nice looking SyntaxError subclass */
    PyObject *json = PyImport_ImportModule("jsonyx");
    if (json == NULL) {
        return;
    }
    PyObject *JSONSyntaxError = PyObject_GetAttrString(json, "JSONSyntaxError");
    Py_DECREF(json);
    if (JSONSyntaxError == NULL) {
        return;
    }

    PyObject *exc;
    exc = PyObject_CallFunction(JSONSyntaxError, "zOOnn", msg, filename, s, start, end);
    if (exc) {
        PyErr_SetObject(JSONSyntaxError, exc);
        Py_DECREF(exc);
    }
    Py_DECREF(JSONSyntaxError);
}

static PyObject *
scanstring_unicode(PyScannerObject *s, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t end, Py_ssize_t *next_end_ptr)
{
    /* Read the JSON string from PyUnicode pystr.
    end is the index of the first character after the quote.
    *next_end_ptr is a return-by-reference index of the character
        after the end quote

    Return value is a new PyUnicode
    */
    PyObject *rval = NULL;
    Py_ssize_t begin = end - 1;
    Py_ssize_t next /* = begin */;

    _PyUnicodeWriter writer;
    _PyUnicodeWriter_Init(&writer);
    writer.overallocate = 1;

    if (end < 0 || len < end) {
        PyErr_SetString(PyExc_ValueError, "end is out of bounds");
        goto bail;
    }
    while (1) {
        /* Find the end of the string or the next escape */
        Py_UCS4 c;
        {
            // Use tight scope variable to help register allocation.
            Py_UCS4 d = 0;
            for (next = end; next < len; next++) {
                d = PyUnicode_READ(kind, str, next);
                if (d == '"' || d == '\\') {
                    break;
                }
                if (d <= 0x1f) {
                    if (d == '\n' || d == '\r') {
                        raise_errmsg("Unterminated string", filename, pystr, begin, next);
                    }
                    else {
                        raise_errmsg("Unescaped control character", filename, pystr, next, next + 1);
                    }
                    goto bail;
                }
            }
            c = d;
        }

        if (c == '"') {
            // Fast path for simple case.
            // DO NOT REMOVE: https://github.com/nineteendo/jsonyx/issues/33
            if (writer.buffer == NULL) {
                rval = PyUnicode_Substring(pystr, end, next);
                end = next;
                break;
            }
        }
        else if (c != '\\') {
            raise_errmsg("Unterminated string", filename, pystr, begin, next);
            goto bail;
        }

        /* Pick up this chunk if it's not zero length */
        if (next != end) {
            if (_PyUnicodeWriter_WriteSubstring(&writer, pystr, end, next) < 0) {
                goto bail;
            }
        }
        if (c == '"') {
            rval = _PyUnicodeWriter_Finish(&writer);
            end = next;
            break;
        }
        next++;
        if (next == len) {
            raise_errmsg("Expecting escaped character", filename, pystr, next, 0);
            goto bail;
        }
        c = PyUnicode_READ(kind, str, next);
        if (c != 'u') {
            /* Non-unicode backslash escapes */
            end = next + 1;
            switch (c) {
                case '"': break;
                case '\\': break;
                case '/': break;
                case 'b': c = '\b'; break;
                case 'f': c = '\f'; break;
                case 'n': c = '\n'; break;
                case 'r': c = '\r'; break;
                case 't': c = '\t'; break;
                default:
                    if (c == '\n' || c == '\r') {
                        raise_errmsg("Expecting escaped character", filename, pystr, end - 1, 0);
                    }
                    else {
                        raise_errmsg("Invalid backslash escape", filename, pystr, end - 2, end);
                    }
                    goto bail;
            }
        }
        else {
            c = 0;
            next++;
            end = next + 4;
            if (end > len) {
                raise_errmsg("Expecting 4 hex digits", filename, pystr, next, -4);
                goto bail;
            }
            /* Decode 4 hex digits */
            for (; next < end; next++) {
                Py_UCS4 digit = PyUnicode_READ(kind, str, next);
                c <<= 4;
                switch (digit) {
                    case '0': case '1': case '2': case '3': case '4':
                    case '5': case '6': case '7': case '8': case '9':
                        c |= (digit - '0'); break;
                    case 'a': case 'b': case 'c': case 'd': case 'e':
                    case 'f':
                        c |= (digit - 'a' + 10); break;
                    case 'A': case 'B': case 'C': case 'D': case 'E':
                    case 'F':
                        c |= (digit - 'A' + 10); break;
                    default:
                        raise_errmsg("Expecting 4 hex digits", filename, pystr, end - 4, -4);
                        goto bail;
                }
            }
            /* Surrogate pair */
            if (Py_UNICODE_IS_HIGH_SURROGATE(c)) {
                if (end + 2 < len &&
                    PyUnicode_READ(kind, str, next++) == '\\' &&
                    PyUnicode_READ(kind, str, next++) == 'u')
                {
                    if (end + 6 > len) {
                        raise_errmsg("Expecting 4 hex digits", filename, pystr, end + 2, -4);
                        goto bail;
                    }
                    Py_UCS4 c2 = 0;
                    /* Decode 4 hex digits */
                    for (; next < end + 6; next++) {
                        Py_UCS4 digit = PyUnicode_READ(kind, str, next);
                        c2 <<= 4;
                        switch (digit) {
                            case '0': case '1': case '2': case '3': case '4':
                            case '5': case '6': case '7': case '8': case '9':
                                c2 |= (digit - '0'); break;
                            case 'a': case 'b': case 'c': case 'd': case 'e':
                            case 'f':
                                c2 |= (digit - 'a' + 10); break;
                            case 'A': case 'B': case 'C': case 'D': case 'E':
                            case 'F':
                                c2 |= (digit - 'A' + 10); break;
                            default:
                                raise_errmsg("Expecting 4 hex digits", filename, pystr, end + 2, -4);
                                goto bail;
                        }
                    }
                    if (Py_UNICODE_IS_LOW_SURROGATE(c2)) {
                        end += 6;
                        c = Py_UNICODE_JOIN_SURROGATES(c, c2);
                    }
                    else if (!s->allow_surrogates) {
                        raise_errmsg("Surrogates are not allowed", filename, pystr, end - 6, end);
                        goto bail;
                    }
                }
                else if (!s->allow_surrogates) {
                    raise_errmsg("Surrogates are not allowed", filename, pystr, end - 6, end);
                    goto bail;
                }
            }
            else if (Py_UNICODE_IS_LOW_SURROGATE(c) && !s->allow_surrogates) {
                raise_errmsg("Surrogates are not allowed", filename, pystr, end - 6, end);
                goto bail;
            }
        }
        if (_PyUnicodeWriter_WriteChar(&writer, c) < 0) {
            goto bail;
        }
    }

    Py_ASSERT(end < len && PyUnicode_READ(kind, str, end) == '"');
    if (rval == NULL) {
        goto bail;
    }
    if (s->str_hook != (PyObject *)&PyUnicode_Type) {
        Py_SETREF(rval, PyObject_CallOneArg(s->str_hook, rval));
    }
    *next_end_ptr = end + 1;
    return rval;

bail:
    *next_end_ptr = -1;
    _PyUnicodeWriter_Dealloc(&writer);
    return NULL;
}

static void
scanner_dealloc(PyObject *self)
{
    PyTypeObject *tp = Py_TYPE(self);
    /* bpo-31095: UnTrack is needed before calling any callbacks */
    PyObject_GC_UnTrack(self);
    (void)scanner_clear(self);
    tp->tp_free(self);
    Py_DECREF(tp);
}

static int
scanner_traverse(PyObject *op, visitproc visit, void *arg)
{
    PyScannerObject *self = PyScannerObject_CAST(op);
    Py_VISIT(Py_TYPE(self));
    Py_VISIT(self->array_hook);
    Py_VISIT(self->bool_hook);
    Py_VISIT(self->float_hook);
    Py_VISIT(self->int_hook);
    Py_VISIT(self->object_hook);
    Py_VISIT(self->str_hook);
    return 0;
}

static int
scanner_clear(PyObject *op)
{
    PyScannerObject *self = PyScannerObject_CAST(op);
    Py_CLEAR(self->array_hook);
    Py_CLEAR(self->bool_hook);
    Py_CLEAR(self->float_hook);
    Py_CLEAR(self->int_hook);
    Py_CLEAR(self->object_hook);
    Py_CLEAR(self->str_hook);
    return 0;
}

static PyObject *
_parse_object_unicode(PyScannerObject *s, PyObject *memo, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t idx, Py_ssize_t *next_idx_ptr)
{
    /* Read a JSON object from PyUnicode pystr.
    idx is the index of the first character after the opening curly brace.
    *next_idx_ptr is a return-by-reference index to the first character after
        the closing curly brace.

    Returns a new dict
    */
    PyObject *val = NULL;
    PyObject *rval = NULL;
    PyObject *key = NULL;
    int use_pairs = s->object_hook != (PyObject *)&PyDict_Type;
    Py_ssize_t next_idx;
    Py_ssize_t obj_idx = idx - 1;
    Py_ssize_t colon_idx;
    Py_ssize_t comma_idx;

    if (use_pairs)
        rval = PyList_New(0);
    else
        rval = PyDict_New();
    if (rval == NULL)
        return NULL;

    /* skip comments after { */
    if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
        goto bail;
    }

    /* only loop if the object is non-empty */
    if (idx >= len || PyUnicode_READ(kind, str, idx) != '}') {
        while (1) {
            PyObject *new_key;
            if (idx >= len) {
                raise_errmsg("Unterminated object", filename, pystr, obj_idx, idx);
                goto bail;
            }

            /* read key */
            if (PyUnicode_READ(kind, str, idx) == '"') {
                key = scanstring_unicode(s, filename, pystr, str, kind, len, idx + 1, &next_idx);
            }
            else if (!Py_UNICODE_ISALPHA(PyUnicode_READ(kind, str, idx)) &&
                     PyUnicode_READ(kind, str, idx) != '_' &&
                     PyUnicode_READ(kind, str, idx) <= '\x7f')
            {
                raise_errmsg("Expecting key", filename, pystr, idx, 0);
                goto bail;
            }
            else {
                next_idx = idx;
                next_idx++;
                while (next_idx < len && (Py_UNICODE_ISALNUM(PyUnicode_READ(kind, str, next_idx)) ||
                                          PyUnicode_READ(kind, str, next_idx) == '_' ||
                                          PyUnicode_READ(kind, str, next_idx) > '\x7f'))
                {
                    next_idx++;
                }
                key = PyUnicode_Substring(pystr, idx, next_idx);
                if (!PyUnicode_IsIdentifier(key)) {
                    raise_errmsg("Expecting key", filename, pystr, idx, 0);
                    goto bail;
                }
                if (!s->allow_unquoted_keys) {
                    raise_errmsg("Unquoted keys are not allowed", filename, pystr, idx, next_idx);
                    goto bail;
                }
            }
            if (key == NULL)
                goto bail;
            if (memo != Py_None) {
                new_key = PyDict_SetDefault(memo, key, key);
                if (new_key == NULL)
                    goto bail;

                // This returns a borrowed reference, while new_key
                // is a strong reference in the case of PyObject_CallOneArg
                Py_SETREF(key, Py_NewRef(new_key));
            }
            colon_idx = idx = next_idx;

            /* skip comments between key and : delimiter, read :, skip comments */
            if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
                goto bail;
            }
            if (idx >= len || PyUnicode_READ(kind, str, idx) != ':') {
                raise_errmsg("Expecting colon", filename, pystr, colon_idx, 0);
                goto bail;
            }
            idx++;
            if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
                goto bail;
            }

            /* read any JSON term */
            val = scan_once_unicode(s, memo, filename, pystr, str, kind, len, idx, &next_idx);
            if (val == NULL)
                goto bail;

            if (use_pairs) {
                PyObject *item = PyTuple_Pack(2, key, val);
                if (item == NULL)
                    goto bail;
                Py_CLEAR(key);
                Py_CLEAR(val);
                int rv = PyList_Append(rval, item);
                Py_DECREF(item);
                if (rv == -1) {
                    goto bail;
                }
            }
            else {
                if (PyDict_SetItem(rval, key, val) < 0)
                    goto bail;
                Py_CLEAR(key);
                Py_CLEAR(val);
            }
            comma_idx = idx = next_idx;

            /* skip comments before } or , */
            if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
                goto bail;
            }

            /* bail if the object is closed or we didn't get the , delimiter */
            if (idx >= len) {
                raise_errmsg("Unterminated object", filename, pystr, obj_idx, idx);
                goto bail;
            }
            if (PyUnicode_READ(kind, str, idx) == ',') {
                comma_idx = idx;
                idx++;

                /* skip comments after , delimiter */
                if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
                    goto bail;
                }
            }
            else if (PyUnicode_READ(kind, str, idx) == '}') {
                break;
            }
            else if (idx == comma_idx) {
                raise_errmsg("Expecting comma", filename, pystr, comma_idx, 0);
                goto bail;
            }
            else if (!s->allow_missing_commas) {
                raise_errmsg("Missing commas are not allowed", filename, pystr, comma_idx, 0);
                goto bail;
            }

            if (idx < len && PyUnicode_READ(kind, str, idx) == '}') {
                if (!s->allow_trailing_comma) {
                    raise_errmsg("Trailing comma is not allowed", filename, pystr, comma_idx, comma_idx + 1);
                    goto bail;
                }
                break;
            }
        }
    }

    Py_ASSERT(idx < len && PyUnicode_READ(kind, str, idx) == '}');
    *next_idx_ptr = idx + 1;

    if (use_pairs) {
        Py_SETREF(rval, PyObject_CallOneArg(s->object_hook, rval));
    }

    return rval;
bail:
    Py_XDECREF(key);
    Py_XDECREF(val);
    Py_XDECREF(rval);
    return NULL;
}

static PyObject *
_parse_array_unicode(PyScannerObject *s, PyObject *memo, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t idx, Py_ssize_t *next_idx_ptr) {
    /* Read a JSON array from PyUnicode pystr.
    idx is the index of the first character after the opening brace.
    *next_idx_ptr is a return-by-reference index to the first character after
        the closing brace.

    Returns a new PyList
    */
    PyObject *val = NULL;
    PyObject *rval;
    Py_ssize_t next_idx;
    Py_ssize_t arr_idx = idx - 1;
    Py_ssize_t comma_idx;

    rval = PyList_New(0);
    if (rval == NULL)
        return NULL;

    /* skip comments after [ */
    if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
        goto bail;
    }

    /* only loop if the array is non-empty */
    if (idx >= len || PyUnicode_READ(kind, str, idx) != ']') {
        while (1) {
            if (idx >= len) {
                raise_errmsg("Unterminated array", filename, pystr, arr_idx, idx);
                goto bail;
            }

            /* read any JSON term  */
            val = scan_once_unicode(s, memo, filename, pystr, str, kind, len, idx, &next_idx);
            if (val == NULL)
                goto bail;

            if (PyList_Append(rval, val) < 0)
                goto bail;

            Py_CLEAR(val);
            comma_idx = idx = next_idx;

            /* skip comments between term and , */
            if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
                goto bail;
            }

            /* bail if the array is closed or we didn't get the , delimiter */
            if (idx >= len) {
                raise_errmsg("Unterminated array", filename, pystr, arr_idx, idx);
                goto bail;
            }
            if (PyUnicode_READ(kind, str, idx) == ',') {
                comma_idx = idx;
                idx++;

                /* skip comments after , */
                if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
                    goto bail;
                }
            }
            else if (PyUnicode_READ(kind, str, idx) == ']') {
                break;
            }
            else if (idx == comma_idx) {
                raise_errmsg("Expecting comma", filename, pystr, comma_idx, 0);
                goto bail;
            }
            else if (!s->allow_missing_commas) {
                raise_errmsg("Missing commas are not allowed", filename, pystr, comma_idx, 0);
                goto bail;
            }

            if (idx < len && PyUnicode_READ(kind, str, idx) == ']') {
                if (!s->allow_trailing_comma) {
                    raise_errmsg("Trailing comma is not allowed", filename, pystr, comma_idx, comma_idx + 1);
                    goto bail;
                }
                break;
            }
        }
    }

    Py_ASSERT(idx < len && PyUnicode_READ(kind, str, idx) == ']');
    *next_idx_ptr = idx + 1;
    if (s->array_hook != (PyObject *)&PyList_Type) {
        Py_SETREF(rval, PyObject_CallOneArg(s->array_hook, rval));
    }
    return rval;
bail:
    Py_XDECREF(val);
    Py_DECREF(rval);
    return NULL;
}

static int
_match_number_unicode(const void *str, int kind, Py_ssize_t len, Py_ssize_t *idx_ptr, int *is_float)
{
    Py_ssize_t idx = *idx_ptr;

    /* read a sign if it's there, make sure it's not the end of the string */
    if (PyUnicode_READ(kind, str, idx) == '-') {
        idx++;
        if (idx >= len) {
            return -1;
        }
    }

    /* read as many integer digits as we find as long as it doesn't start with 0 */
    if (PyUnicode_READ(kind, str, idx) >= '1' && PyUnicode_READ(kind, str, idx) <= '9') {
        idx++;
        while (idx < len && PyUnicode_READ(kind, str, idx) >= '0' && PyUnicode_READ(kind, str, idx) <= '9') idx++;
    }
    /* if it starts with 0 we only expect one integer digit */
    else if (PyUnicode_READ(kind, str, idx) == '0') {
        idx++;
    }
    /* no integer digits, error */
    else {
        return -1;
    }

    /* if the next char is '.' followed by a digit then read all float digits */
    if (idx + 1 < len && PyUnicode_READ(kind, str, idx) == '.' && PyUnicode_READ(kind, str, idx + 1) >= '0' && PyUnicode_READ(kind, str, idx + 1) <= '9') {
        *is_float = 1;
        idx += 2;
        while (idx < len && PyUnicode_READ(kind, str, idx) >= '0' && PyUnicode_READ(kind, str, idx) <= '9') idx++;
    }

    /* if the next char is 'e' or 'E' then maybe read the exponent (or backtrack) */
    if (idx + 1 < len && (PyUnicode_READ(kind, str, idx) == 'e' || PyUnicode_READ(kind, str, idx) == 'E')) {
        Py_ssize_t e_start = idx;
        idx++;

        /* read an exponent sign if present */
        if (idx + 1 < len && (PyUnicode_READ(kind, str, idx) == '-' || PyUnicode_READ(kind, str, idx) == '+')) idx++;

        /* read all digits */
        while (idx < len && PyUnicode_READ(kind, str, idx) >= '0' && PyUnicode_READ(kind, str, idx) <= '9') idx++;

        /* if we got a digit, then parse as float. if not, backtrack */
        if (PyUnicode_READ(kind, str, idx - 1) >= '0' && PyUnicode_READ(kind, str, idx - 1) <= '9') {
            *is_float = 1;
        }
        else {
            idx = e_start;
        }
    }

    *idx_ptr = idx;
    return 0;
}

static PyObject *
_parse_number_unicode(PyScannerObject *s, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t start, Py_ssize_t *next_idx_ptr) {
    /* Read a JSON number from PyUnicode pystr.
    idx is the index of the first character of the number
    *next_idx_ptr is a return-by-reference index to the first character after
        the number.

    Returns a new PyObject representation of that number: PyLong, or PyFloat.
    */
    Py_ssize_t idx = start;
    int is_float = 0;
    PyObject *rval;
    PyObject *custom_func;

    if (_match_number_unicode(str, kind, len, &idx, &is_float) < 0) {
        raise_errmsg("Expecting value", filename, pystr, start, 0);
        return NULL;
    }

    if (is_float && s->float_hook != (PyObject *)&PyFloat_Type)
        custom_func = s->float_hook;
    else if (!is_float && s->int_hook != (PyObject *) &PyLong_Type)
        custom_func = s->int_hook;
    else
        custom_func = NULL;

    *next_idx_ptr = idx;
    if (custom_func) {
        /* copy the section we determined to be a number */
        PyObject *numstr = PyUnicode_FromKindAndData(kind,
                                                     (char*)str + kind * start,
                                                     idx - start);
        if (numstr == NULL)
            return NULL;
        rval = PyObject_CallOneArg(custom_func, numstr);
        Py_DECREF(numstr);
    }
    else {
        Py_ssize_t i, n;

        n = idx - start;
        if (!is_float && n <= 19) {
            if (PyUnicode_READ(kind, str, start) == '-') {
                /* integer with at most 18 digits (excluding sign) fits in
                   long long (10 ** 18 - 1 < 2 ** 63 <= 10 ** 19 - 1) */
                long long value = 0;
                for (i = start + 1; i < idx; i++) {
                    value = value * 10 - (PyUnicode_READ(kind, str, i) - '0');
                }
                return PyLong_FromLongLong(value);
            }
            else {
                /* integer with at most 19 digits fits in unsigned long
                   long (10 ** 19 - 1 < 2 ** 64 - 1 <= 10 ** 20 - 1) */
                unsigned long long value = 0;
                for (i = start; i < idx; i++) {
                    value = value * 10 + (PyUnicode_READ(kind, str, i) - '0');
                }
                return PyLong_FromUnsignedLongLong(value);
            }
        }

        /* Straight conversion to ASCII, to avoid costly conversion of
           decimal unicode digits (which cannot appear here) */
        char stackbuf[64];
        char *buf = stackbuf;
        if (n + 1 > (Py_ssize_t)sizeof(stackbuf)) {
            buf = PyMem_Malloc(n + 1);
            if (buf == NULL) {
                PyErr_NoMemory();
                return NULL;
            }
        }
        for (i = 0; i < n; i++) {
            buf[i] = (char) PyUnicode_READ(kind, str, i + start);
        }
        buf[n] = '\0';
        if (is_float) {
            double d = -1.0;
            ffc_result result = ffc_from_chars_double(buf, buf + n, &d);
            if (result.outcome == FFC_OUTCOME_INVALID_INPUT || result.ptr != buf + n) {
                PyErr_SetString(PyExc_ValueError, "invalid floating-point number");
                rval = NULL;
            }
            else {
                rval = PyFloat_FromDouble(d);
            }
        }
        else {
            rval = PyLong_FromString(buf, NULL, 10);
        }
        if (buf != stackbuf) {
            PyMem_Free(buf);
        }
    }
    return rval;
}

static PyObject *
scan_once_unicode(PyScannerObject *s, PyObject *memo, PyObject *filename, PyObject *pystr, const void *str, int kind, Py_ssize_t len, Py_ssize_t idx, Py_ssize_t *next_idx_ptr)
{
    /* Read one JSON term (of any kind) from PyUnicode pystr.
    idx is the index of the first character of the term
    *next_idx_ptr is a return-by-reference index to the first character after
        the number.

    Returns a new PyObject representation of the term.
    */
    PyObject *res;

    if (idx < 0) {
        PyErr_SetString(PyExc_ValueError, "idx cannot be negative");
        return NULL;
    }
    if (idx >= len) {
        raise_errmsg("Expecting value", filename, pystr, idx, 0);
        return NULL;
    }

    switch (PyUnicode_READ(kind, str, idx)) {
        case '"':
            /* string */
            return scanstring_unicode(s, filename, pystr, str, kind, len, idx + 1, next_idx_ptr);
        case '{':
            /* object */
            if (_Py_EnterRecursiveCall(" while decoding a JSON object "
                                       "from a unicode string"))
                return NULL;
            res = _parse_object_unicode(s, memo, filename, pystr, str, kind, len, idx + 1, next_idx_ptr);
            _Py_LeaveRecursiveCall();
            return res;
        case '[':
            /* array */
            if (_Py_EnterRecursiveCall(" while decoding a JSON array "
                                       "from a unicode string"))
                return NULL;
            res = _parse_array_unicode(s, memo, filename, pystr, str, kind, len, idx + 1, next_idx_ptr);
            _Py_LeaveRecursiveCall();
            return res;
        case 'n':
            /* null */
            if ((idx + 3 < len) && PyUnicode_READ(kind, str, idx + 1) == 'u' && PyUnicode_READ(kind, str, idx + 2) == 'l' && PyUnicode_READ(kind, str, idx + 3) == 'l') {
                *next_idx_ptr = idx + 4;
                Py_RETURN_NONE;
            }
            break;
        case 't':
            /* true */
            if ((idx + 3 < len) && PyUnicode_READ(kind, str, idx + 1) == 'r' && PyUnicode_READ(kind, str, idx + 2) == 'u' && PyUnicode_READ(kind, str, idx + 3) == 'e') {
                *next_idx_ptr = idx + 4;
                if (s->bool_hook != (PyObject *)&PyBool_Type) {
                    return PyObject_CallOneArg(s->bool_hook, Py_True);
                }
                Py_RETURN_TRUE;
            }
            break;
        case 'f':
            /* false */
            if ((idx + 4 < len) && PyUnicode_READ(kind, str, idx + 1) == 'a' &&
                PyUnicode_READ(kind, str, idx + 2) == 'l' &&
                PyUnicode_READ(kind, str, idx + 3) == 's' &&
                PyUnicode_READ(kind, str, idx + 4) == 'e')
            {
                *next_idx_ptr = idx + 5;
                if (s->bool_hook != (PyObject *)&PyBool_Type) {
                    return PyObject_CallOneArg(s->bool_hook, Py_False);
                }
                Py_RETURN_FALSE;
            }
            break;
        case 'N':
            /* NaN */
            if ((idx + 2 < len) && PyUnicode_READ(kind, str, idx + 1) == 'a' &&
                PyUnicode_READ(kind, str, idx + 2) == 'N')
            {
                if (!s->allow_nan_and_infinity) {
                    raise_errmsg("NaN is not allowed", filename, pystr, idx, idx + 3);
                    return NULL;
                }
                *next_idx_ptr = idx + 3;
                if (s->float_hook != (PyObject *)&PyFloat_Type) {
                    res = PyUnicode_FromStringAndSize("NaN", 3);
                    if (res == NULL) {
                        return NULL;
                    }
                    Py_SETREF(res, PyObject_CallOneArg(s->float_hook, res));
                    return res;
                }
                Py_RETURN_NAN;
            }
            break;
        case 'I':
            /* Infinity */
            if ((idx + 7 < len) && PyUnicode_READ(kind, str, idx + 1) == 'n' &&
                PyUnicode_READ(kind, str, idx + 2) == 'f' &&
                PyUnicode_READ(kind, str, idx + 3) == 'i' &&
                PyUnicode_READ(kind, str, idx + 4) == 'n' &&
                PyUnicode_READ(kind, str, idx + 5) == 'i' &&
                PyUnicode_READ(kind, str, idx + 6) == 't' &&
                PyUnicode_READ(kind, str, idx + 7) == 'y')
            {
                if (!s->allow_nan_and_infinity) {
                    raise_errmsg("Infinity is not allowed", filename, pystr, idx, idx + 8);
                    return NULL;
                }
                *next_idx_ptr = idx + 8;
                if (s->float_hook != (PyObject *)&PyFloat_Type) {
                    res = PyUnicode_FromStringAndSize("Infinity", 8);
                    if (res == NULL) {
                        return NULL;
                    }
                    Py_SETREF(res, PyObject_CallOneArg(s->float_hook, res));
                    return res;
                }
                Py_RETURN_INF(+1);
            }
            break;
        case '-':
            /* -Infinity */
            if ((idx + 8 < len) && PyUnicode_READ(kind, str, idx + 1) == 'I' &&
                PyUnicode_READ(kind, str, idx + 2) == 'n' &&
                PyUnicode_READ(kind, str, idx + 3) == 'f' &&
                PyUnicode_READ(kind, str, idx + 4) == 'i' &&
                PyUnicode_READ(kind, str, idx + 5) == 'n' &&
                PyUnicode_READ(kind, str, idx + 6) == 'i' &&
                PyUnicode_READ(kind, str, idx + 7) == 't' &&
                PyUnicode_READ(kind, str, idx + 8) == 'y')
            {
                *next_idx_ptr = idx + 9;
                if (!s->allow_nan_and_infinity) {
                    raise_errmsg("-Infinity is not allowed", filename, pystr, idx, idx + 9);
                    return NULL;
                }
                if (s->float_hook != (PyObject *)&PyFloat_Type) {
                    res = PyUnicode_FromStringAndSize("-Infinity", 9);
                    if (res == NULL) {
                        return NULL;
                    }
                    Py_SETREF(res, PyObject_CallOneArg(s->float_hook, res));
                    return res;
                }
                Py_RETURN_INF(-1);
            }
            break;
    }
    /* Didn't find a string, object, array, or named constant. Look for a number. */
    return _parse_number_unicode(s, filename, pystr, str, kind, len, idx, next_idx_ptr);
}

static PyObject *
scanner_call(PyObject *op, PyObject *args, PyObject *kwds)
{
    PyScannerObject *s = PyScannerObject_CAST(op);
    /* Python callable interface to scan_once_{str,unicode} */
    PyObject *filename;
    PyObject *pystr;
    PyObject *rval;
    const void *str;
    int kind;
    Py_ssize_t len;
    Py_ssize_t idx = 0;
    Py_ssize_t next_idx = -1;
    static char *kwlist[] = {"filename", "string", NULL};
    if (!PyArg_ParseTupleAndKeywords(args, kwds, "UU:scanner", kwlist, &filename, &pystr)) {
        return NULL;
    }
    str = PyUnicode_DATA(pystr);
    kind = PyUnicode_KIND(pystr);
    len = PyUnicode_GET_LENGTH(pystr);
    if (len > 0 && PyUnicode_READ_CHAR(pystr, 0) == L'\ufeff') {
        raise_errmsg("Unexpected UTF-8 BOM", filename, pystr, 0, 1);
        return NULL;
    }
    if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0)
    {
        return NULL;
    }
    PyObject *memo;
    if (s->cache_keys) {
        memo = PyDict_New();
        if (memo == NULL) {
            return NULL;
        }
    }
    else {
        // Py_None is a borrowed reference, while memo is a strong one
        memo = Py_NewRef(Py_None);
    }
    rval = scan_once_unicode(s, memo, filename, pystr, str, kind, len, idx, &next_idx);
    Py_DECREF(memo);
    if (rval == NULL) {
        return NULL;
    }
    idx = next_idx;
    if (_skip_comments(s, filename, pystr, str, kind, len, &idx) < 0) {
        return NULL;
    }
    if (idx < len) {
        raise_errmsg("Expecting end of file", filename, pystr, idx, 0);
        return NULL;
    }
    return rval;
}

static PyObject *
scanner_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"array_hook", "bool_hook", "float_hook",
                             "int_hook", "object_hook", "str_hook",
                             "allow_comments", "allow_missing_commas",
                             "allow_nan_and_infinity", "allow_surrogates",
                             "allow_trailing_comma", "allow_unquoted_keys",
                             "cache_keys", NULL};

    PyScannerObject *s;
    PyObject *bool_hook, *float_hook, *int_hook, *object_hook, *array_hook;
    PyObject *str_hook;
    int allow_comments, allow_missing_commas, allow_nan_and_infinity;
    int allow_surrogates, allow_trailing_comma, allow_unquoted_keys;
    int cache_keys;

    if (!PyArg_ParseTupleAndKeywords(args, kwds, "OOOOOOppppppp:make_scanner", kwlist,
        &array_hook, &bool_hook, &float_hook, &int_hook, &object_hook,
        &str_hook,
        &allow_comments, &allow_missing_commas, &allow_nan_and_infinity,
        &allow_surrogates, &allow_trailing_comma, &allow_unquoted_keys,
        &cache_keys))
        return NULL;

    s = (PyScannerObject *)type->tp_alloc(type, 0);
    if (s == NULL) {
        return NULL;
    }

    s->array_hook = Py_NewRef(array_hook);
    s->bool_hook = Py_NewRef(bool_hook);
    s->float_hook = Py_NewRef(float_hook);
    s->int_hook = Py_NewRef(int_hook);
    s->object_hook = Py_NewRef(object_hook);
    s->str_hook = Py_NewRef(str_hook);
    s->allow_comments = allow_comments;
    s->allow_missing_commas = allow_missing_commas;
    s->allow_nan_and_infinity = allow_nan_and_infinity;
    s->allow_surrogates = allow_surrogates;
    s->allow_trailing_comma = allow_trailing_comma;
    s->allow_unquoted_keys = allow_unquoted_keys;
    s->cache_keys = cache_keys;
    return (PyObject *)s;
}

PyDoc_STRVAR(scanner_doc, "Make JSON scanner");

static PyType_Slot PyScannerType_slots[] = {
    {Py_tp_doc, (void *)scanner_doc},
    {Py_tp_dealloc, scanner_dealloc},
    {Py_tp_call, scanner_call},
    {Py_tp_traverse, scanner_traverse},
    {Py_tp_clear, scanner_clear},
    {Py_tp_new, scanner_new},
    {0, 0}
};

static PyType_Spec PyScannerType_spec = {
    .name = "_jsonyx.Scanner",
    .basicsize = sizeof(PyScannerObject),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HAVE_GC,
    .slots = PyScannerType_slots,
};

static PyObject *
encoder_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"array_types", "bool_types", "float_formatter",
                             "float_types", "hook", "indent", "int_formatter",
                             "int_types", "object_types", "str_types", "end",
                             "item_separator", "key_separator",
                             "long_item_separator", "max_indent_level",
                             "allow_nan_and_infinity", "allow_non_str_keys",
                             "allow_surrogates", "check_circular",
                             "ensure_ascii", "indent_leaves", "quoted_keys",
                             "skipkeys", "sort_keys", "trailing_comma", NULL};

    PyEncoderObject *s;
    PyObject *bool_types, *float_formatter, *float_types, *hook, *indent;
    PyObject *int_formatter, *int_types, *object_types, *array_types;
    PyObject *str_types;
    PyObject *end, *item_separator, *key_separator, *long_item_separator;
    PyObject *null_literal = NULL, *true_literal = NULL, *false_literal = NULL;
    PyObject *string_delimiter = NULL, *array_start = NULL, *array_end = NULL;
    PyObject *object_start = NULL, *object_end = NULL;
    Py_ssize_t max_indent_level;
    int allow_nan_and_infinity, allow_non_str_keys, allow_surrogates;
    int check_circular, ensure_ascii, indent_leaves, quoted_keys, skipkeys;
    int sort_keys, trailing_comma;

    if (!PyArg_ParseTupleAndKeywords(args, kwds, "OOOOOOOOOOUUUUnpppppppppp:make_encoder", kwlist,
        &array_types, &bool_types, &float_formatter, &float_types, &hook,
        &indent, &int_formatter, &int_types, &object_types, &str_types,
        &end, &item_separator, &key_separator, &long_item_separator,
        &max_indent_level,
        &allow_nan_and_infinity, &allow_non_str_keys, &allow_surrogates,
        &check_circular, &ensure_ascii, &indent_leaves, &quoted_keys,
        &skipkeys, &sort_keys, &trailing_comma))
        return NULL;

    null_literal = PyUnicode_FromStringAndSize("null", 4);
    if (null_literal == NULL) {
        goto bail;
    }
    true_literal = PyUnicode_FromStringAndSize("true", 4);
    if (true_literal == NULL) {
        goto bail;
    }
    false_literal = PyUnicode_FromStringAndSize("false", 5);
    if (false_literal == NULL) {
        goto bail;
    }
    string_delimiter = PyUnicode_FromOrdinal('"');
    if (string_delimiter == NULL) {
        goto bail;
    }
    array_start = PyUnicode_FromOrdinal('[');
    if (array_start == NULL) {
        goto bail;
    }
    array_end = PyUnicode_FromOrdinal(']');
    if (array_end == NULL) {
        goto bail;
    }
    object_start = PyUnicode_FromOrdinal('{');
    if (object_start == NULL) {
        goto bail;
    }
    object_end = PyUnicode_FromOrdinal('}');
    if (object_end == NULL) {
        goto bail;
    }

    s = (PyEncoderObject *)type->tp_alloc(type, 0);
    if (s == NULL) {
        goto bail;
    }

    s->array_types = Py_NewRef(array_types);
    s->bool_types = Py_NewRef(bool_types);
    s->hook = Py_NewRef(hook);
    s->float_formatter = Py_NewRef(float_formatter);
    s->float_types = Py_NewRef(float_types);
    s->indent = Py_NewRef(indent);
    s->int_formatter = Py_NewRef(int_formatter);
    s->int_types = Py_NewRef(int_types);
    s->object_types = Py_NewRef(object_types);
    s->str_types = Py_NewRef(str_types);
    s->end = Py_NewRef(end);
    s->item_separator = Py_NewRef(item_separator);
    s->key_separator = Py_NewRef(key_separator);
    s->long_item_separator = Py_NewRef(long_item_separator);
    s->null_literal = null_literal;
    s->true_literal = true_literal;
    s->false_literal = false_literal;
    s->string_delimiter = string_delimiter;
    s->array_start = array_start;
    s->array_end = array_end;
    s->object_start = object_start;
    s->object_end = object_end;
    s->max_indent_level = max_indent_level;
    s->allow_nan_and_infinity = allow_nan_and_infinity;
    s->allow_non_str_keys = allow_non_str_keys;
    s->allow_surrogates = allow_surrogates;
    s->check_circular = check_circular;
    s->ensure_ascii = ensure_ascii;
    s->indent_leaves = indent_leaves;
    s->quoted_keys = quoted_keys;
    s->skipkeys = skipkeys;
    s->sort_keys = sort_keys;
    s->trailing_comma = trailing_comma;
    return (PyObject *)s;

bail:
    Py_XDECREF(null_literal);
    Py_XDECREF(true_literal);
    Py_XDECREF(false_literal);
    Py_XDECREF(string_delimiter);
    Py_XDECREF(array_start);
    Py_XDECREF(array_end);
    Py_XDECREF(object_start);
    Py_XDECREF(object_end);
    return NULL;
}


/* indent_cache is a list that contains intermixed values at even and odd
 * positions:
 *
 * 2*k   : '\n' + indent * k
 *         strings written after opening and before closing brackets
 * 2*k-1 : item_separator + '\n' + indent * k
 *         strings written between items
 *
 * Its size is always an odd number.
 */
static PyObject *
create_indent_cache()
{
    PyObject *newline_indent = PyUnicode_FromOrdinal('\n');
    if (newline_indent == NULL) {
        return NULL;
    }
    PyObject *indent_cache = PyList_New(1);
    if (indent_cache == NULL) {
        Py_DECREF(newline_indent);
        return NULL;
    }
    PyList_SET_ITEM(indent_cache, 0, newline_indent);
    return indent_cache;
}

/* Extend indent_cache by adding values for the next level.
 * It should have values for the indent_level-1 level before the call.
 */
static int
update_indent_cache(PyEncoderObject *s,
                    Py_ssize_t indent_level, PyObject *indent_cache)
{
    if (indent_level * 2 < PyList_GET_SIZE(indent_cache)) {
        return 0;
    }

    PyObject *newline_indent = NULL;
    PyObject *separator_indent = NULL;

    Py_ASSERT(indent_level * 2 == PyList_GET_SIZE(indent_cache) + 1);
    Py_ASSERT(indent_level > 0);
    newline_indent = PyList_GET_ITEM(indent_cache, (indent_level - 1)*2);
    newline_indent = PyUnicode_Concat(newline_indent, s->indent);
    if (newline_indent == NULL) {
        goto bail;
    }
    separator_indent = PyUnicode_Concat(s->item_separator, newline_indent);
    if (separator_indent == NULL) {
        goto bail;
    }
    if (PyList_Append(indent_cache, separator_indent) < 0 ||
        PyList_Append(indent_cache, newline_indent) < 0)
    {
        goto bail;
    }
    Py_DECREF(separator_indent);
    Py_DECREF(newline_indent);
    return 0;

bail:
    Py_XDECREF(separator_indent);
    Py_XDECREF(newline_indent);
    return -1;
}

static int
write_ASCII_string(_PyUnicodeWriter *writer, PyObject *writefunc, PyObject *pystr, const char *str, Py_ssize_t len) {
    if (writefunc == Py_None) {
        return _PyUnicodeWriter_WriteASCIIString(writer, str, len);
    }
    PyObject *encoded;
    if (pystr != NULL) {
        // pystr is a borrowed reference, while encoded is a strong one
        encoded = Py_NewRef(pystr);
    }
    else {
        encoded = PyUnicode_FromStringAndSize(str, len);
        if (encoded == NULL) {
            return -1;
        }
    }
    Py_SETREF(encoded, PyObject_CallOneArg(writefunc, encoded));
    if (encoded == NULL) {
        return -1;
    }
    Py_DECREF(encoded);
    return 0;
}

static int
write_str(_PyUnicodeWriter *writer, PyObject *writefunc, PyObject *pystr) {
    if (writefunc == Py_None) {
        return _PyUnicodeWriter_WriteStr(writer, pystr);
    }
    PyObject *encoded = PyObject_CallOneArg(writefunc, pystr);
    if (encoded == NULL) {
        return -1;
    }
    Py_DECREF(encoded);
    return 0;
}

static int
write_char(_PyUnicodeWriter *writer, PyObject *writefunc, PyObject *pystr, Py_UCS4 ch) {
    if (writefunc == Py_None) {
        return _PyUnicodeWriter_WriteChar(writer, ch);
    }
    PyObject *encoded = PyObject_CallOneArg(writefunc, pystr);
    if (encoded == NULL) {
        return -1;
    }
    Py_DECREF(encoded);
    return 0;
}

static PyObject *
encoder_call(PyObject *op, PyObject *args, PyObject *kwds)
{
    /* Python callable interface to encoder_listencode_obj */
    static char *kwlist[] = {"obj", "writer", "latin1", NULL};
    PyObject *obj;
    PyObject *writefunc;
    _PyUnicodeWriter writer;
    int latin1;
    PyEncoderObject *s = PyEncoderObject_CAST(op);

    if (!PyArg_ParseTupleAndKeywords(args, kwds, "OOp:encode", kwlist,
        &obj, &writefunc,
        &latin1))
        return NULL;

    _PyUnicodeWriter_Init(&writer);
    writer.overallocate = 1;

    PyObject *indent_cache = NULL;
    PyObject *markers = NULL;
    if (s->indent != Py_None) {
        indent_cache = create_indent_cache();
        if (indent_cache == NULL) {
            goto bail;
        }
    }
    if (s->check_circular) {
        markers = PySet_New(NULL);
        if (markers == NULL) {
            goto bail;
        }
    }
    else {
        markers = Py_None;
    }
    if (encoder_listencode_obj(s, markers, &writer, writefunc, latin1, obj, 0, indent_cache)) {
        goto bail;
    }

    if (write_str(&writer, writefunc, s->end) < 0) {
        goto bail;
    }
    Py_DECREF(markers);
    return _PyUnicodeWriter_Finish(&writer);

bail:
    _PyUnicodeWriter_Dealloc(&writer);
    Py_XDECREF(indent_cache);
    Py_XDECREF(markers);
    return NULL;
}

static int
encoder_write_float_exact(PyEncoderObject *s, _PyUnicodeWriter *writer, PyObject *writefunc, PyObject *obj)
{
    /* Write the JSON representation of a PyFloat into writer. */
    double i = PyFloat_AS_DOUBLE(obj);
    if (isfinite(i)) {
        // Similar to float_repr(), but writes directly into writer
        char buf[zmij_double_buffer_size];
        char *end = zmij_detail_write(i, buf);
        return write_ASCII_string(writer, writefunc, NULL, buf, (Py_ssize_t)(end - buf));
    }
    const char *str;
    size_t len;
    if (i > 0) {
        str = "Infinity";
        len = 8;
    }
    else if (i < 0) {
        str = "-Infinity";
        len = 9;
    }
    else {
        str = "NaN";
        len = 3;
    }
    if (!s->allow_nan_and_infinity) {
        PyErr_Format(PyExc_ValueError, "%s is not allowed", str);
        return -1;
    }
    return write_ASCII_string(writer, writefunc, NULL, str, len);
}

static PyObject *
encoder_encode_float_exact(PyEncoderObject *s, PyObject *obj)
{
    /* Return the JSON representation of a PyFloat. */
    double i = PyFloat_AS_DOUBLE(obj);
    if (isfinite(i)) {
        char buf[zmij_double_buffer_size];
        char *end = zmij_detail_write(i, buf);
        return PyUnicode_FromStringAndSize(buf, (Py_ssize_t)(end - buf));
    }
    PyObject *encoded;
    if (i > 0) {
        encoded = PyUnicode_FromStringAndSize("Infinity", 8);
    }
    else if (i < 0) {
        encoded = PyUnicode_FromStringAndSize("-Infinity", 9);
    }
    else {
        encoded = PyUnicode_FromStringAndSize("NaN", 3);
    }
    if (encoded == NULL) {
        return NULL;
    }
    if (!s->allow_nan_and_infinity) {
        PyErr_Format(PyExc_ValueError, "%U is not allowed", encoded);
        Py_DECREF(encoded);
        return NULL;
    }
    return encoded;
}

static PyObject *
encoder_encode_number(PyEncoderObject *s, PyObject *encoded)
{
    /* Return the JSON representation of a number. */
    const void *str;
    int kind;
    Py_ssize_t len;

    str = PyUnicode_DATA(encoded);
    kind = PyUnicode_KIND(encoded);
    len = PyUnicode_GET_LENGTH(encoded);

    Py_ssize_t match_len = 0;
    int _is_float = 0;
    if (_match_number_unicode(str, kind, len, &match_len, &_is_float) >= 0 &&
        match_len == len)
    {
        return Py_NewRef(encoded);
    }

    PyObject *normalized = PyObject_CallMethod(encoded, "lower", NULL);
    if (normalized == NULL) {
        return NULL;
    }

    if (PyUnicode_CompareWithASCIIString(normalized, "nan") == 0)
    {
        Py_SETREF(normalized, PyUnicode_FromStringAndSize("NaN", 3));
    }
    else if (PyUnicode_CompareWithASCIIString(normalized, "inf") == 0 ||
             PyUnicode_CompareWithASCIIString(normalized, "infinity") == 0)
    {
        Py_SETREF(normalized, PyUnicode_FromStringAndSize("Infinity", 8));
    }
    else if (PyUnicode_CompareWithASCIIString(normalized, "-inf") == 0 ||
             PyUnicode_CompareWithASCIIString(normalized, "-infinity") == 0)
    {
        Py_SETREF(normalized, PyUnicode_FromStringAndSize("-Infinity", 9));
    }
    else {
        Py_DECREF(normalized);
        PyErr_Format(PyExc_ValueError, "%U is not a valid JSON number", encoded);
        return NULL;
    }

    if (normalized == NULL) {
        return NULL;
    }

    if (!s->allow_nan_and_infinity) {
        PyErr_Format(PyExc_ValueError, "%U is not allowed", normalized);
        Py_DECREF(normalized);
        return NULL;
    }

    return normalized;
}

static PyObject *
encoder_encode_int(PyEncoderObject *s, PyObject *obj)
{
    PyObject *encoded;
    if (s->int_formatter == (PyObject *)&PyUnicode_Type) {
        encoded = PyObject_Str(obj);
    }
    else {
        encoded = PyObject_CallOneArg(s->int_formatter, obj);
    }
    if (encoded == NULL) {
        return NULL;
    }
    Py_SETREF(encoded, encoder_encode_number(s, encoded));
    return encoded;
}

static PyObject *
encoder_encode_float(PyEncoderObject *s, PyObject *obj)
{
    PyObject *encoded;
    if (s->float_formatter == (PyObject *)&PyUnicode_Type) {
        encoded = PyObject_Str(obj);
    }
    else {
        encoded = PyObject_CallOneArg(s->float_formatter, obj);
    }
    if (encoded == NULL) {
        return NULL;
    }
    Py_SETREF(encoded, encoder_encode_number(s, encoded));
    return encoded;
}

static int
_steal_accumulate(_PyUnicodeWriter *writer, PyObject *writefunc, PyObject *stolen)
{
    /* Append stolen and then decrement its reference count */
    int rval = write_str(writer, writefunc, stolen);
    Py_DECREF(stolen);
    return rval;
}

static int
encoder_write_string(PyEncoderObject *s, _PyUnicodeWriter *writer, PyObject *writefunc, int latin1, PyObject *obj)
{
    /* Return the JSON representation of a string */
    PyObject *encoded;
    if (write_char(writer, writefunc, s->string_delimiter, '"') < 0) {
        return -1;
    }
    if (s->ensure_ascii) {
        encoded = ascii_escape_unicode(s, obj);
    }
    else if (latin1) {
        encoded = latin1_escape_unicode(s, obj);
    }
    else {
        encoded = escape_unicode(obj);
    }
    if (encoded == NULL)
        return -1;
    if (_steal_accumulate(writer, writefunc, encoded) < 0) {
        return -1;
    }
    return write_char(writer, writefunc, s->string_delimiter, '"');
}

static int
encoder_listencode_obj(PyEncoderObject *s, PyObject *markers,
                       _PyUnicodeWriter *writer, PyObject *writefunc,
                       int latin1, PyObject *obj, Py_ssize_t indent_level,
                       PyObject *indent_cache)
{
    /* Encode Python object obj to a JSON term */
    PyObject *encoded;
    int rv;

    if (s->hook != Py_None) {
        obj = PyObject_CallOneArg(s->hook, obj);
        if (obj == NULL) {
            return -1;
        }
    }
    if (obj == Py_None) {
      return write_ASCII_string(writer, writefunc, s->null_literal, "null", 4);
    }
    else if (obj == Py_True) {
        return write_ASCII_string(writer, writefunc, s->true_literal, "true", 4);
    }
    else if (obj == Py_False) {
        return write_ASCII_string(writer, writefunc, s->false_literal, "false", 5);
    }
    else if (PyUnicode_Check(obj)) {
        if (PyUnicode_CheckExact(obj)) {
            // obj is a borrowed reference, while encoded is a strong one
            encoded = Py_NewRef(obj);
        } else {
            encoded = PyObject_Str(obj);
        }
        if (encoded == NULL)
            return -1;
        rv = encoder_write_string(s, writer, writefunc, latin1, encoded);
        Py_DECREF(encoded);
        return rv;
    }
    else if (PyLong_Check(obj)) {
        if (PyLong_CheckExact(obj) && s->int_formatter == (PyObject *)&PyUnicode_Type) {
            // Fast-path for exact integers
#if PY_VERSION_HEX < 0x03100000
            int overflow = 0;
            long long value = PyLong_AsLongLongAndOverflow(obj, &overflow);
            if (overflow == 0) {
                /* long long fits in at most 19 digits (excluding
                   sign) (10 ** 18 - 1 < 2 ** 63 <= 10 ** 19 - 1) */
                char buffer[20];
                char *p = buffer + sizeof(buffer);
                if (value < 0) {
                    unsigned long long n = (unsigned long long)(-(value + 1)) + 1;
                    do {
                        *--p = '0' + (n % 10);
                        n /= 10;
                    } while (n);
                    *--p = '-';
                }
                else {
                    unsigned long long n = (unsigned long long)value;
                    do {
                        *--p = '0' + (n % 10);
                        n /= 10;
                    } while (n);
                }

                return write_ASCII_string(writer, writefunc, NULL, p, (Py_ssize_t)(buffer + sizeof(buffer) - p));
            }
#endif
#if PY_VERSION_HEX >= 0x030E0000
            if (writefunc == Py_None) {
                return PyUnicodeWriter_WriteRepr((PyUnicodeWriter*)writer, obj);
            }
#endif
            encoded = PyObject_Str(obj);
        }
        else {
            encoded = encoder_encode_int(s, obj);
        }
        if (encoded == NULL)
            return -1;
        return _steal_accumulate(writer, writefunc, encoded);
    }
    else if (PyFloat_Check(obj)) {
        if (PyFloat_CheckExact(obj) && s->float_formatter == (PyObject *)&PyUnicode_Type) {
            return encoder_write_float_exact(s, writer, writefunc, obj);
        }
        encoded = encoder_encode_float(s, obj);
        if (encoded == NULL)
            return -1;
        return _steal_accumulate(writer, writefunc, encoded);
    }
    else if (PyList_Check(obj) || PyTuple_Check(obj)) {
        if (_Py_EnterRecursiveCall(" while encoding a JSON object"))
            return -1;
        rv = encoder_listencode_sequence(s, markers, writer, writefunc, latin1, obj, indent_level, indent_cache);
        _Py_LeaveRecursiveCall();
        return rv;
    }
    else if (PyAnyDict_Check(obj)) {
        if (_Py_EnterRecursiveCall(" while encoding a JSON object"))
            return -1;
        rv = encoder_listencode_mapping(s, markers, writer, writefunc, latin1, obj, indent_level, indent_cache);
        _Py_LeaveRecursiveCall();
        return rv;
    }
    else if (PyObject_IsInstance(obj, s->bool_types)) {
        if (PyErr_Occurred())
            return -1;
        rv = PyObject_IsTrue(obj);
        if (rv == -1) {
            return -1;
        }
        else if (rv) {
            return write_ASCII_string(writer, writefunc, s->true_literal, "true", 4);
        }
        else {
            return write_ASCII_string(writer, writefunc, s->false_literal, "false", 5);
        }
    }
    else if (PyObject_IsInstance(obj, s->str_types)) {
        if (PyErr_Occurred())
            return -1;
        encoded = PyObject_Str(obj);
        if (encoded == NULL)
            return -1;
        rv = encoder_write_string(s, writer, writefunc, latin1, encoded);
        Py_DECREF(encoded);
        return rv;
    }
    else if (PyObject_IsInstance(obj, s->int_types))
    {
        if (PyErr_Occurred())
            return -1;
        encoded = encoder_encode_int(s, obj);
        if (encoded == NULL)
            return -1;
        return _steal_accumulate(writer, writefunc, encoded);
    }
    else if (PyObject_IsInstance(obj, s->float_types))
    {
        if (PyErr_Occurred())
            return -1;
        encoded = encoder_encode_float(s, obj);
        if (encoded == NULL)
            return -1;
        return _steal_accumulate(writer, writefunc, encoded);
    }
    else if (PyObject_IsInstance(obj, s->array_types))
    {
        // See https://github.com/python/cpython/issues/123593 
        if (PyErr_Occurred())
            return -1;

        if (_Py_EnterRecursiveCall(" while encoding a JSON object"))
            return -1;
        rv = encoder_listencode_sequence(s, markers, writer, writefunc, latin1, obj, indent_level, indent_cache);
        _Py_LeaveRecursiveCall();
        return rv;
    }
    else if (PyObject_IsInstance(obj, s->object_types)) {
        if (PyErr_Occurred())
            return -1;

        if (_Py_EnterRecursiveCall(" while encoding a JSON object"))
            return -1;
        rv = encoder_listencode_mapping(s, markers, writer, writefunc, latin1, obj, indent_level, indent_cache);
        _Py_LeaveRecursiveCall();
        return rv;
    }
    else {
        PyErr_Format(PyExc_TypeError,
                     "%.100s is not JSON serializable", Py_TYPE(obj)->tp_name);
        return -1;
    }
}

static int
encoder_encode_key_value(PyEncoderObject *s, PyObject *markers,
                         _PyUnicodeWriter *writer, PyObject *writefunc,
                         int latin1, bool *first, bool indented, PyObject *key,
                         PyObject *value, Py_ssize_t indent_level,
                         PyObject *indent_cache, PyObject *item_separator)
{
    PyObject *encoded = NULL;

    if (s->hook != Py_None) {
        key = PyObject_CallOneArg(s->hook, key);
        if (key == NULL) {
            return -1;
        }
    }
    if (PyUnicode_Check(key)) {
        if (PyUnicode_CheckExact(key)) {
            // key is a borrowed reference, while encoded is a strong one
            encoded = Py_NewRef(key);
        } else {
            encoded = PyObject_Str(key);
        }
    }
    else if (PyObject_IsInstance(key, s->str_types)) {
        if (PyErr_Occurred())
            return -1;
        encoded = PyObject_Str(key);
    }
    else {
        if (key == Py_None) {
            // null_literal is a borrowed reference, while encoded is a strong one
            encoded = Py_NewRef(s->null_literal);
        }
        else if (key == Py_True) {
            // true_literal is a borrowed reference, while encoded is a strong one
            encoded = Py_NewRef(s->true_literal);
        }
        else if (key == Py_False) {
            // false_literal is a borrowed reference, while encoded is a strong one
            encoded = Py_NewRef(s->false_literal);
        }
        else if (PyLong_Check(key)) {
            if (PyLong_CheckExact(key) && s->int_formatter == (PyObject *)&PyUnicode_Type) {
                encoded = PyObject_Str(key);
            }
            else {
                encoded = encoder_encode_int(s, key);
            }
        }
        else if (PyFloat_Check(key)) {
            if (PyFloat_CheckExact(key) && s->float_formatter == (PyObject *)&PyUnicode_Type) {
                encoded = encoder_encode_float_exact(s, key);
            }
            else {
                encoded = encoder_encode_float(s, key);
            }
        }
        else if (PyObject_IsInstance(key, s->bool_types)) {
            if (PyErr_Occurred())
                return -1;
            int rv = PyObject_IsTrue(key);
            if (rv == -1) {
                return -1;
            }
            // true_literal and false_literal are borrowed references, while encoded is a strong one
            encoded = Py_NewRef(rv ? s->true_literal : s->false_literal);
        }
        else if (PyObject_IsInstance(key, s->int_types))
        {
            if (PyErr_Occurred())
                return -1;
            encoded = encoder_encode_int(s, key);
        }
        else if (PyObject_IsInstance(key, s->float_types))
        {
            if (PyErr_Occurred())
                return -1;
            encoded = encoder_encode_float(s, key);
        }
        else if (s->skipkeys) {
            return 0;
        }
        else {
            PyErr_Format(PyExc_TypeError,
                         "Keys must be str, not %.100s", Py_TYPE(key)->tp_name);
            return -1;
        }

        if (!s->allow_non_str_keys) {
            Py_XDECREF(encoded);
            if (s->skipkeys) {
                return 0;
            }

            PyErr_SetString(PyExc_TypeError, "Non-string keys are not allowed");
            return -1;
        }
    }

    if (encoded == NULL) {
        return -1;
    }

    if (*first) {
        *first = false;
        if (indented &&
            write_str(writer, writefunc, PyList_GET_ITEM(indent_cache, indent_level * 2)) < 0)
        {
            Py_DECREF(encoded);
            return -1;
        }
    }
    else {
        if (write_str(writer, writefunc, item_separator) < 0) {
            Py_DECREF(encoded);
            return -1;
        }
    }

    if (s->quoted_keys || !PyUnicode_IsIdentifier(encoded) ||
        (s->ensure_ascii && !PyUnicode_IS_ASCII(key)))
    {
        int rv = encoder_write_string(s, writer, writefunc, latin1, encoded);
        Py_DECREF(encoded);
        if (rv < 0) {
            return -1;
        }
    }
    else {
        if (!s->ensure_ascii && latin1) {
            Py_SETREF(encoded, latin1_escape_unicode(s, encoded));
            if (encoded == NULL) {
                return -1;
            }
        }
        if (_steal_accumulate(writer, writefunc, encoded) < 0) {
            return -1;
        }
    }

    if (write_str(writer, writefunc, s->key_separator) < 0) {
        return -1;
    }
    if (encoder_listencode_obj(s, markers, writer, writefunc, latin1, value, indent_level, indent_cache) < 0) {
        return -1;
    }
    return 0;
}

static inline int
_encoder_is_indented_mapping_lock_held(PyEncoderObject *s, PyObject *values)
{
    PyObject *obj = NULL;
    for (Py_ssize_t  i = 0; i < PyList_GET_SIZE(values); i++) {
        obj = PyList_GET_ITEM(values, i);
        // gh-142831: s->hook() can invoke user code hat mutates the values
        // list, invalidating this borrowed ref.
        Py_INCREF(obj);
        PyObject *new_obj;
        if (s->hook != Py_None) {
            new_obj = PyObject_CallOneArg(s->hook, obj);
            if (new_obj == NULL) {
                goto bail;
            }
        } else {
            new_obj = obj;
        }
        if (PyList_Check(new_obj) || PyTuple_Check(new_obj) ||
            PyAnyDict_Check(new_obj) ||
            PyObject_IsInstance(new_obj, s->array_types) ||
            PyObject_IsInstance(new_obj, s->object_types))
        {
            if (PyErr_Occurred()) {
                goto bail;
            }
            Py_DECREF(obj);
            return 1;
        }
        Py_DECREF(obj);
    }

    return 0;

bail:
    Py_DECREF(obj);
    return -1;
}

static inline int
_encoder_encode_mapping_lock_held(PyEncoderObject *s, PyObject *markers,
                            _PyUnicodeWriter *writer, PyObject *writefunc,
                            int latin1, bool *first, bool indented,
                            PyObject *items, Py_ssize_t indent_level,
                            PyObject *indent_cache, PyObject *separator)
{
    PyObject *item = NULL;
    PyObject *key, *value;
    for (Py_ssize_t  i = 0; i < PyList_GET_SIZE(items); i++) {
        item = PyList_GET_ITEM(items, i);
        // gh-142831: encoder_encode_key_value() can invoke user code that
        // mutates the items list, invalidating this borrowed ref.
        Py_INCREF(item);
        if (!PyTuple_Check(item) || PyTuple_GET_SIZE(item) != 2) {
            PyErr_SetString(PyExc_ValueError, "items must return 2-tuples");
            goto bail;
        }

        key = PyTuple_GET_ITEM(item, 0);
        value = PyTuple_GET_ITEM(item, 1);
        if (encoder_encode_key_value(s, markers, writer, writefunc, latin1,
                                     first, indented, key, value, indent_level,
                                     indent_cache, separator) < 0)
        {
            goto bail;
        }
        Py_DECREF(item);
    }

    return 0;

bail:
    Py_DECREF(item);
    return -1;
}

static inline int
_encoder_encode_dict_lock_held(PyEncoderObject *s, PyObject *markers,
                         _PyUnicodeWriter *writer, PyObject *writefunc,
                         int latin1, bool *first, PyObject *dct, bool indented,
                         Py_ssize_t indent_level, PyObject *indent_cache,
                         PyObject *separator)
{
    PyObject *key, *value;
    Py_ssize_t pos = 0;
    while (PyDict_Next(dct, &pos, &key, &value)) {
        // gh-145244: encoder_encode_key_value() can invoke user code that
        // mutates the dict, invalidating these borrowed refs.
        Py_INCREF(key);
        Py_INCREF(value);
        if (encoder_encode_key_value(s, markers, writer, writefunc, latin1,
                                     first, indented, key, value, indent_level,
                                     indent_cache, separator) < 0)
        {
            Py_DECREF(key);
            Py_DECREF(value);
            return -1;
        }
        Py_DECREF(key);
        Py_DECREF(value);
    }
    // PyDict_Next could return an error, we need to handle it
    if (PyErr_Occurred())
        return -1;
    return 0;
}

static int Py_TEST_AND_SET_SEEN(PyObject *op)
{
    if (_Py_IsImmortal(op)) {
        return 0;
    }
#ifdef Py_GIL_DISABLED
    return (atomic_fetch_or((_Atomic(uint32_t)*)&op->ob_ref_local, Py_SEEN_FLAG) & Py_SEEN_FLAG) != 0;
#else
    int rv = (op->ob_refcnt & Py_SEEN_FLAG) != 0;
    op->ob_refcnt |= Py_SEEN_FLAG;
    return rv;
#endif
}

static void Py_UNSET_SEEN(PyObject *op)
{
    if (_Py_IsImmortal(op)) {
        return;
    }
#ifdef Py_GIL_DISABLED
    atomic_fetch_and((_Atomic(uint32_t)*)&op->ob_ref_local, ~Py_SEEN_FLAG);
#else
    op->ob_refcnt &= ~Py_SEEN_FLAG;
#endif
}

static int
encoder_listencode_mapping(PyEncoderObject *s, PyObject *markers,
                           _PyUnicodeWriter *writer, PyObject *writefunc,
                           int latin1, PyObject *mapping,
                           Py_ssize_t indent_level, PyObject *indent_cache)
{
    /* Encode Python mapping to a JSON term */
    PyObject *ident = NULL;
    bool first = true;

    if (markers != Py_None && Py_TEST_AND_SET_SEEN(mapping)) {
        int has_key;
        ident = PyLong_FromVoidPtr(mapping);
        if (ident == NULL)
            goto bail;
        has_key = PySet_Contains(markers, ident);
        if (has_key == -1)
        {
            goto bail;
        }
        if (has_key) {
            PyErr_SetString(PyExc_ValueError, "Unexpected circular reference");
            goto bail;
        }
        if (PySet_Add(markers, ident) < 0) {
            goto bail;
        }
    }

    if (write_char(writer, writefunc, s->object_start, '{') < 0)
        goto bail;

    int indented;
    if (s->indent == Py_None || indent_level >= s->max_indent_level) {
        indented = false;
    }
    else if (s->indent_leaves) {
        indented = true;
    }
    else {
        PyObject *values = PyMapping_Values(mapping);
        if (values == NULL)
            goto bail;
        Py_BEGIN_CRITICAL_SECTION(values);
        indented = _encoder_is_indented_mapping_lock_held(s, values);
        Py_END_CRITICAL_SECTION();
        Py_DECREF(values);
        if (indented < 0) {
            goto bail;
        }
    }

    PyObject *separator;
    if (!indented) {
        separator = s->long_item_separator; // borrowed reference
    }
    else {
        Py_ASSERT(s->indent != Py_None);
        indent_level++;
        if (update_indent_cache(s, indent_level, indent_cache) < 0) {
            goto bail;
        }
        separator = PyList_GET_ITEM(indent_cache, indent_level * 2 - 1);
    }

    if (s->sort_keys || !PyAnyDict_CheckExact(mapping)) {
        PyObject *items = PyMapping_Items(mapping);
        if (items == NULL || (s->sort_keys && PyList_Sort(items) < 0)) {
            Py_XDECREF(items);
            goto bail;
        }

        int result;
        Py_BEGIN_CRITICAL_SECTION(items);
        result = _encoder_encode_mapping_lock_held(s, markers, writer,
                    writefunc, latin1, &first, indented, items, indent_level,
                    indent_cache, separator);
        Py_END_CRITICAL_SECTION();
        Py_DECREF(items);
        if (result < 0) {
            goto bail;
        }
    } else {
        int result;
        Py_BEGIN_CRITICAL_SECTION(mapping);
        result = _encoder_encode_dict_lock_held(s, markers, writer, writefunc,
                            latin1, &first, mapping, indented, indent_level,
                            indent_cache, separator);
        Py_END_CRITICAL_SECTION();
        if (result < 0) {
            goto bail;
        }
    }

    if (markers != Py_None) {
        Py_UNSET_SEEN(mapping);
        if (ident != NULL && PySet_Discard(markers, ident) < 0)
            goto bail;
    }
    Py_CLEAR(ident);
    if (!first && indented) {
        indent_level--;
        if ((s->trailing_comma && write_str(writer, writefunc, s->item_separator) < 0) ||
            write_str(writer, writefunc, PyList_GET_ITEM(indent_cache, indent_level * 2)) < 0)
        {
            goto bail;
        }
    }

    if (write_char(writer, writefunc, s->object_end, '}') < 0)
        goto bail;
    return 0;

bail:
    if (markers != Py_None) {
        Py_UNSET_SEEN(mapping);
    }
    Py_XDECREF(ident);
    return -1;
}

static inline int
_encoder_is_indented_sequence_lock_held(PyEncoderObject *s, PyObject *s_fast)
{
    PyObject *obj = NULL;
    for (Py_ssize_t i = 0; i < PySequence_Fast_GET_SIZE(s_fast); i++) {
        obj = PySequence_Fast_GET_ITEM(s_fast, i);
        // gh-142831: s->hook() can invoke user code hat mutates the sequence,
        // invalidating this borrowed ref.
        Py_INCREF(obj);
        PyObject *new_obj;
        if (s->hook != Py_None) {
            new_obj = PyObject_CallOneArg(s->hook, obj);
            if (new_obj == NULL) {
                goto bail;
            }
        } else {
            new_obj = obj;
        }
        if (PyList_Check(new_obj) || PyTuple_Check(new_obj) ||
            PyAnyDict_Check(new_obj) ||
            PyObject_IsInstance(new_obj, s->array_types) ||
            PyObject_IsInstance(new_obj, s->object_types))
        {
            if (PyErr_Occurred()) {
                goto bail;
            }
            Py_DECREF(obj);
            return 1;
        }

        Py_DECREF(obj);
    }

    return 0;

bail:
    Py_DECREF(obj);
    return -1;
}

static inline int
_encoder_encode_sequence_lock_held(PyEncoderObject *s, PyObject *markers,
    _PyUnicodeWriter *writer, PyObject *writefunc, int latin1, bool *first,
    PyObject *s_fast, bool indented, Py_ssize_t indent_level,
    PyObject *indent_cache, PyObject *separator)
{
    PyObject *obj = NULL;
    for (Py_ssize_t i = 0; i < PySequence_Fast_GET_SIZE(s_fast); i++) {
        obj = PySequence_Fast_GET_ITEM(s_fast, i);
        // gh-142831: encoder_listencode_obj() can invoke user code hat mutates
        // the sequence, invalidating this borrowed ref.
        Py_INCREF(obj);
        if (*first) {
            *first = false;
            if (indented &&
                write_str(writer, writefunc, PyList_GET_ITEM(indent_cache, indent_level * 2)) < 0)
            {
                goto bail;
            }
        } else {
            if (write_str(writer, writefunc, separator) < 0) {
                goto bail;
            }
        }
        if (encoder_listencode_obj(s, markers, writer, writefunc, latin1, obj, indent_level, indent_cache)) {
            goto bail;
        }
        Py_DECREF(obj);
    }
    return 0;

bail:
    Py_DECREF(obj);
    return -1;
}

static int
encoder_listencode_sequence(PyEncoderObject *s, PyObject *markers,
                            _PyUnicodeWriter *writer, PyObject *writefunc,
                            int latin1, PyObject *seq, Py_ssize_t indent_level,
                            PyObject *indent_cache)
{
    PyObject *ident = NULL;
    PyObject *s_fast = NULL;

    s_fast = PySequence_Fast(seq, "encoder_listencode_list needs a sequence");
    if (s_fast == NULL)
        return -1;

    if (markers != Py_None && Py_TEST_AND_SET_SEEN(seq)) {
        int has_key;
        ident = PyLong_FromVoidPtr(seq);
        if (ident == NULL)
            goto bail;
        has_key = PySet_Contains(markers, ident);
        if (has_key == -1)
            goto bail;

        if (has_key) {
            PyErr_SetString(PyExc_ValueError, "Unexpected circular reference");
            goto bail;
        }
        if (PySet_Add(markers, ident) < 0) {
            goto bail;
        }
    }

    if (write_char(writer, writefunc, s->array_start, '[') < 0)
        goto bail;

    int indented;
    if (s->indent == Py_None || indent_level >= s->max_indent_level) {
        indented = false;
    }
    else if (s->indent_leaves) {
        indented = true;
    }
    else {
        Py_BEGIN_CRITICAL_SECTION(s_fast);
        indented = _encoder_is_indented_sequence_lock_held(s, s_fast);
        Py_END_CRITICAL_SECTION();
    }

    PyObject *separator;
    if (!indented) {
        separator = s->long_item_separator; // borrowed reference
    }
    else {
        Py_ASSERT(s->indent != Py_None);
        indent_level++;
        if (update_indent_cache(s, indent_level, indent_cache) < 0) {
            goto bail;
        }
        separator = PyList_GET_ITEM(indent_cache, indent_level * 2 - 1);
    }
    bool first = true;
    int result;
    Py_BEGIN_CRITICAL_SECTION(s_fast);
    result = _encoder_encode_sequence_lock_held(s, markers, writer, writefunc,
                     latin1, &first, s_fast, indented, indent_level,
                     indent_cache, separator);
    Py_END_CRITICAL_SECTION();
    if (result < 0) {
        goto bail;
    }
    if (markers != Py_None) {
        Py_UNSET_SEEN(seq);
        if (ident != NULL && PySet_Discard(markers, ident) < 0)
            goto bail;
    }
    Py_CLEAR(ident);

    if (!first && indented) {
        indent_level--;
        if ((s->trailing_comma && write_str(writer, writefunc, s->item_separator) < 0) ||
            write_str(writer, writefunc, PyList_GET_ITEM(indent_cache, indent_level * 2)) < 0)
        {
            goto bail;
        }
    }

    if (write_char(writer, writefunc, s->array_end, ']') < 0)
        goto bail;
    Py_DECREF(s_fast);
    return 0;

bail:
    if (markers != Py_None) {
        Py_UNSET_SEEN(seq);
    }
    Py_XDECREF(ident);
    Py_DECREF(s_fast);
    return -1;
}

static void
encoder_dealloc(PyObject *self)
{
    PyTypeObject *tp = Py_TYPE(self);
    /* bpo-31095: UnTrack is needed before calling any callbacks */
    PyObject_GC_UnTrack(self);
    (void)encoder_clear(self);
    tp->tp_free(self);
    Py_DECREF(tp);
}

static int
encoder_traverse(PyObject *op, visitproc visit, void *arg)
{
    PyEncoderObject *self = PyEncoderObject_CAST(op);
    Py_VISIT(Py_TYPE(self));
    Py_VISIT(self->array_types);
    Py_VISIT(self->bool_types);
    Py_VISIT(self->hook);
    Py_VISIT(self->float_formatter);
    Py_VISIT(self->float_types);
    Py_VISIT(self->indent);
    Py_VISIT(self->int_formatter);
    Py_VISIT(self->int_types);
    Py_VISIT(self->object_types);
    Py_VISIT(self->str_types);
    Py_VISIT(self->end);
    Py_VISIT(self->item_separator);
    Py_VISIT(self->key_separator);
    Py_VISIT(self->long_item_separator);
    Py_VISIT(self->null_literal);
    Py_VISIT(self->true_literal);
    Py_VISIT(self->false_literal);
    Py_VISIT(self->string_delimiter);
    Py_VISIT(self->array_start);
    Py_VISIT(self->array_end);
    Py_VISIT(self->object_start);
    Py_VISIT(self->object_end);
    return 0;
}

static int
encoder_clear(PyObject *op)
{
    PyEncoderObject *self = PyEncoderObject_CAST(op);
    /* Deallocate Encoder */
    Py_CLEAR(self->array_types);
    Py_CLEAR(self->bool_types);
    Py_CLEAR(self->hook);
    Py_CLEAR(self->float_formatter);
    Py_CLEAR(self->float_types);
    Py_CLEAR(self->indent);
    Py_CLEAR(self->int_formatter);
    Py_CLEAR(self->int_types);
    Py_CLEAR(self->object_types);
    Py_CLEAR(self->str_types);
    Py_CLEAR(self->end);
    Py_CLEAR(self->item_separator);
    Py_CLEAR(self->key_separator);
    Py_CLEAR(self->long_item_separator);
    Py_CLEAR(self->null_literal);
    Py_CLEAR(self->true_literal);
    Py_CLEAR(self->false_literal);
    Py_CLEAR(self->string_delimiter);
    Py_CLEAR(self->array_start);
    Py_CLEAR(self->array_end);
    Py_CLEAR(self->object_start);
    Py_CLEAR(self->object_end);
    return 0;
}

PyDoc_STRVAR(encoder_doc, "Make JSON encoder");

static PyType_Slot PyEncoderType_slots[] = {
    {Py_tp_doc, (void *)encoder_doc},
    {Py_tp_dealloc, encoder_dealloc},
    {Py_tp_call, encoder_call},
    {Py_tp_traverse, encoder_traverse},
    {Py_tp_clear, encoder_clear},
    {Py_tp_new, encoder_new},
    {0, 0}
};

static PyType_Spec PyEncoderType_spec = {
    .name = "_jsonyx.Encoder",
    .basicsize = sizeof(PyEncoderObject),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HAVE_GC,
    .slots = PyEncoderType_slots
};

PyDoc_STRVAR(module_doc,
"json speedups\n");

static int
_json_exec(PyObject *module)
{
    PyObject *PyScannerType = PyType_FromSpec(&PyScannerType_spec);
    int rc = PyModule_AddObject(module, "make_scanner", PyScannerType);
    if (rc < 0) {
        Py_XDECREF(PyScannerType);
        return -1;
    }

    PyObject *PyEncoderType = PyType_FromSpec(&PyEncoderType_spec);
    rc = PyModule_AddObject(module, "make_encoder", PyEncoderType);
    if (rc < 0) {
        Py_XDECREF(PyEncoderType);
        return -1;
    }

    return 0;
}

static PyModuleDef_Slot _json_slots[] = {
    {Py_mod_exec, _json_exec},
#if defined Py_mod_multiple_interpreters && defined Py_MOD_PER_INTERPRETER_GIL_SUPPORTED
    {Py_mod_multiple_interpreters, Py_MOD_PER_INTERPRETER_GIL_SUPPORTED},
#endif
#if defined Py_mod_gil && defined Py_MOD_GIL_NOT_USED
    {Py_mod_gil, Py_MOD_GIL_NOT_USED},
#endif
    {0, NULL}
};

static struct PyModuleDef jsonmodule = {
    .m_base = PyModuleDef_HEAD_INIT,
    .m_name = "_jsonyx",
    .m_doc = module_doc,
    .m_slots = _json_slots,
};

PyMODINIT_FUNC
PyInit__jsonyx(void)
{
    return PyModuleDef_Init(&jsonmodule);
}
