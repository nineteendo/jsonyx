How-to Guide
============

Replicating the default behaviour of :mod:`json`
------------------------------------------------

.. versionchanged:: 2.0 Added :data:`jsonyx.allow.NON_STR_KEYS`
.. versionchanged:: 2.2 Added ``cache_keys`` (default :python:`False` instead
    of :python:`True`)
.. versionchanged:: 2.7 Added ``stream``

.. code-block:: diff

    ->>> import json
    +>>> import jsonyx as json
     >>> json.dump(
     ...     obj,
     ...     fp,
    +...     allow=(
    +...         json.allow.NAN_AND_INFINITY | json.allow.NON_STR_KEYS
    +...         | json.allow.SURROGATES
    +...     ),
    +...     end="",
    +...     ensure_ascii=True,
    +...     stream=True
     ... )
     >>> json.load(
     ...     fp,
    +...     allow=json.allow.NAN_AND_INFINITY | json.allow.SURROGATES,
    +...     cache_keys=True
     ... )

Encoding and decoding protocol-based objects
--------------------------------------------

.. versionadded:: 2.0

.. _additional_types:

Encoding protocol-based objects
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. versionchanged:: 2.4 Made :class:`frozendict` serializable by default.

By default, protocol types are encoded from instances of the corresponding
Python types shown below. Additional types can be registered with ``types``.

.. tabularcolumns:: \X{1}{4}\X{1}{4}\X{1}{2}
.. table::
    :class: longtable

    ================== ===================================== ===================================================================================
    Type               Default                               Required methods
    ================== ===================================== ===================================================================================
    :python:`"array"`  :class:`list` and :class:`tuple`      :meth:`~object.__iter__` or :meth:`~object.__len__` and :meth:`~object.__getitem__`
    :python:`"bool"`   :python:`True` and :python:`False`    :meth:`~object.__bool__`, :meth:`~object.__len__` or neither (:json:`true`)
    :python:`"float"`  :class:`float`                        :meth:`~object.__str__` or :meth:`~object.__repr__`
    :python:`"int"`    :class:`int`                          :meth:`~object.__str__` or :meth:`~object.__repr__`
    :python:`"null"`   :python:`None`                        none (not extensible)
    :python:`"object"` :class:`dict` and :class:`frozendict` :meth:`!values` and :meth:`!items`
    :python:`"str"`    :class:`str`                          :meth:`~object.__str__` or :meth:`~object.__repr__`
    ================== ===================================== ===================================================================================

Example with :mod:`numpy`:

>>> import jsonyx as json
>>> import numpy as np
>>> obj = np.array([
...     np.bool_(), np.int8(), np.uint8(), np.int16(), np.uint16(), np.int32(),
...     np.uint32(), np.intp(), np.uintp(), np.int64(), np.uint64(), np.float16(),
...     np.float32(), np.float64(), np.str_()
... ], dtype="O")
>>> types = {
...     "array": np.ndarray,
...     "bool": np.bool_,
...     "float": np.floating,
...     "int": np.integer,
...     "str": np.str_
... }
>>> json.dump(obj, types=types)
[false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, ""]

.. note:: Custom types must be registered manually, :mod:`jsonyx` does not
    infer serializability based on method presence.
.. warning:: Avoid specifying ABCs for ``types``, that is very slow.

.. _decoding_hooks:

Decoding protocol-based objects
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

By default, decoded protocol types are converted to the corresponding Python
types shown below. The conversion can be customized with ``hooks``.

.. tabularcolumns:: \X{1}{4}\X{1}{4}\X{1}{2}
.. table::
    :class: longtable

    ================== ======================= ==========================================================================
    Hook               Default                 Called with
    ================== ======================= ==========================================================================
    :python:`"array"`  :class:`list`           :class:`list`
    :python:`"bool"`   :class:`bool`           :python:`True` or :python:`False`
    :python:`"float"`  :class:`float`          :class:`str`
    :python:`"int"`    :class:`int`            :class:`str`
    :python:`"null"`   :class:`types.NoneType` nothing (not customizable)
    :python:`"object"` :class:`dict`           :class:`list` [:class:`tuple` [:data:`~typing.Any`, :data:`~typing.Any`] ]
    :python:`"str"`    :class:`str`            :class:`str`
    ================== ======================= ==========================================================================

Example with :mod:`numpy`:

>>> import jsonyx as json
>>> from functools import partial
>>> import numpy as np
>>> hooks = {
...     "array": partial(np.array, dtype="O"),
...     "bool": np.bool_,
...     "float": np.float64,
...     "int": np.int64,
...     "str": np.str_
... }
>>> json.loads('[false, 0.0, 0, ""]', hooks=hooks)
array([np.False_, np.float64(0.0), np.int64(0), np.str_('')], dtype=object)

Using :class:`decimal.Decimal` instead of :class:`float`
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

>>> import jsonyx as json
>>> from decimal import Decimal
>>> json.loads("1.1", hooks={"float": Decimal})
Decimal('1.1')
>>> json.dump(Decimal('1.1'), types={"float": Decimal})
1.1

Using :class:`multidict.MultiDict` instead of :class:`dict`
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

>>> import jsonyx as json
>>> from multidict import MultiDict
>>> json.loads('{"a": 1, "a": 2, "a": 3}', hooks={"object": MultiDict})
<MultiDict('a': 1, 'a': 2, 'a': 3)>
>>> obj = MultiDict([('a', 1), ('a', 2), ('a', 3)])
>>> json.dump(obj, types={"object": MultiDict})
{"a": 1, "a": 2, "a": 3}

Encoding and decoding arbitrary objects
---------------------------------------

.. versionadded:: 2.1

.. _encoding_hook:

Encoding arbitrary objects
^^^^^^^^^^^^^^^^^^^^^^^^^^

>>> import jsonyx as json
>>> from functools import singledispatch
>>> @singledispatch
... def type_to_obj_hook(obj):
...     return obj
... 
>>> @type_to_obj_hook.register(complex)
... def complex_to_obj_hook(obj):
...     return {"__type__": "complex", "real": obj.real, "imag": obj.imag}
... 
>>> json.dump(1 + 2j, hook=type_to_obj_hook)
{"__type__": "complex", "real": 1.0, "imag": 2.0}

.. warning:: This function is called for **every object** during encoding, even
  if the object is normally serializable.
.. seealso:: The :mod:`pickle` and :mod:`shelve` modules which are better
    suited for this.

Decoding arbitrary objects
^^^^^^^^^^^^^^^^^^^^^^^^^^

>>> import jsonyx as json
>>> obj_to_type_hooks = {}
>>> def obj_to_type_hook(items):
...     obj = dict(items)
...     if "__type__" in obj:
...         return obj_to_type_hooks[obj["__type__"]](obj)
...     return obj
... 
>>> obj_to_type_hooks["complex"] = lambda obj: complex(obj["real"], obj["imag"])
>>> s = '{"__type__": "complex", "real": 1.0, "imag": 2.0}'
>>> json.loads(s, hooks={"object": obj_to_type_hook})
(1+2j)

.. note:: :python:`hooks["object"]` is called with a list of tuples, not a
    dict.
.. seealso:: The :mod:`pickle` and :mod:`shelve` modules which are better
    suited for this.

.. _compact_float_formatter:
.. _formatters:

Formatting numbers
------------------

.. versionadded:: 2.4

By default, numbers are formatted using :class:`str`. Custom formatters can
be registered with ``formatters``. Formatters must return a string containing
a valid JSON number.

.. tabularcolumns:: \X{1}{4}\X{1}{4}\X{1}{2}
.. table::
    :class: longtable

    ================= ============= ==========================================
    Formatter         Default       Called with
    ================= ============= ==========================================
    :python:`"float"` :class:`str`  :class:`float` or :python:`types["float"]`
    :python:`"int"`   :class:`str`  :class:`int` or :python:`types["int"]`
    ================= ============= ==========================================

Compact float example:

>>> import jsonyx as json
>>> from decimal import Decimal
>>> def compact_float_formatter(x):
...     default = repr(x)
...     scientific = f"{Decimal(default).normalize():e}".replace("e+", "e")
...     return min(default, scientific, key=len)
... 
>>> json.dump([0.001, 10.0], formatters={"float": compact_float_formatter})
[1e-3, 1e1]

.. note:: Case variations of :python:`["nan", "inf", "infinity", "-inf",
    "-infinity"]` are normalized.

:pypi:`dramatic`-like output
----------------------------

.. versionadded:: 2.7

Recorded with `asciinema <https://asciinema.org>`_ by
`Marcin Kulik <https://hachyderm.io/@ku1ik>`_.

.. only:: not latex

    .. tab:: Animation

        .. image:: /_images/light/dramatic.gif
            :class: highlight only-light

        .. image:: /_images/dark/dramatic.gif
            :class: highlight only-dark

.. tab:: Code

    >>> import jsonyx as json
    >>> from time import sleep
    >>> class SleepWriter:
    ...     def __init__(self, delay):
    ...         self.delay = delay
    ...     def write(self, chunk):
    ...         print(end=chunk, flush=True)
    ...         sleep(self.delay)
    ... 
    >>> json.dump(list(range(100)), SleepWriter(0.01), stream=True)
    [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 2
    2, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 4
    2, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 6
    2, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 8
    2, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99]
    >>>

Encoding :class:`enum.ReprEnum`
-------------------------------

>>> import jsonyx as json
>>> from enum import ReprEnum
>>> class MyEnum(int, ReprEnum):
...     ZERO = 0
... 
>>> json.dump(MyEnum.ZERO)
0

.. warning:: Don't use :class:`enum.Enum`, because it overrides the string
    representation.

Encoding and decoding big integers
----------------------------------

Python has a global limit for converting between :class:`int` and :class:`str`.
If you need to process integers exceeding this limit, use
:func:`sys.set_int_max_str_digits` to increase it:

>>> import jsonyx as json
>>> from sys import set_int_max_str_digits
>>> set_int_max_str_digits(0)
>>> json.loads("9" * 5_000) == 10 ** 5_000 - 1
True
>>> len(json.dumps(10 ** 5_000))
5002

See :ref:`int_max_str_digits` for more information.

Better Unicode errors
---------------------

.. versionadded:: 2.0

Better Unicode encode errors
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

>>> import jsonyx as json
>>> try:
...     "café".encode("ascii")
... except UnicodeEncodeError as exc:
...     raise json.TruncatedSyntaxError(
...         f"(unicode error) {exc}", "<string>", exc.object, exc.start, exc.end,
...     ) from None
...
Traceback (most recent call last):
  File "<string>", line 1, column 4-5
    café
       ^
jsonyx.TruncatedSyntaxError: (unicode error) 'ascii' codec can't encode character '\xe9' in position 3: ordinal not in range(128)

.. _better_decoding_error:

Better Unicode decode errors
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

>>> import jsonyx as json
>>> try:
...     b"caf\xe9".decode("ascii")
... except UnicodeDecodeError as exc:
...     doc = exc.object.decode(exc.encoding, "replace")
...     start = exc.object[:exc.start].decode(exc.encoding, "replace")
...     end = exc.object[:exc.end].decode(exc.encoding, "replace")
...     raise json.TruncatedSyntaxError(
...         f"(unicode error) {exc}", "<string>", doc, len(start), len(end),
...     ) from None
...
Traceback (most recent call last):
  File "<string>", line 1, column 4-5
    caf�
       ^
jsonyx.TruncatedSyntaxError: (unicode error) 'ascii' codec can't decode byte 0xe9 in position 3: ordinal not in range(128)

.. seealso:: :func:`jsonyx.format_syntax_error` for formatting the exception.
