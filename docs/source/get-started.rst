Getting Started
===============

.. _installation:

Installation
------------

To use :mod:`jsonyx`, first install it using pip,
`pipx <https://pipx.pypa.io>`_ or `conda <https://docs.conda.io>`_:

.. tab:: pip

    .. tab:: PyPI

        .. only:: latex

            .. rubric:: pip (PyPI)

        .. code-block:: console

            (.venv) $ pip install -U jsonyx

    .. tab:: GitHub

        .. only:: latex

            .. rubric:: pip (GitHub)

        .. code-block:: console

            (.venv) $ pip install --force-reinstall git+https://github.com/nineteendo/jsonyx

.. tab:: pipx

    .. tab:: PyPI

        .. only:: latex

            .. rubric:: pipx (PyPI)

        .. code-block:: console

            $ pipx install jsonyx

    .. tab:: GitHub

        .. only:: latex

            .. rubric:: pipx (GitHub)

        .. code-block:: console

            $ pipx install -f git+https://github.com/nineteendo/jsonyx

.. tab:: conda

    .. tab:: conda-forge

        .. only:: latex

            .. rubric:: conda (conda-forge)

        .. code-block:: console

            (base) $ conda install conda-forge::jsonyx

Check if the correct version is installed
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. versionadded:: 2.0

.. code-block:: console

    $ jsonyx --version
    jsonyx 2.8.0 (C extension)

.. warning:: If the version number is followed by ``(Python)``, the performance
    will be up to 58.20x slower for encoding, 190.50x for incremental encoding
    and 83.53x for decoding, so make sure you have a
    `C compiler <https://wiki.python.org/moin/WindowsCompilers>`_ installed on
    Windows.

Quick start
-----------

Encoding basic Python object hierarchies
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. versionchanged:: 2.0 Made :class:`tuple` serializable by default.
.. versionchanged:: 2.8 Added :func:`jsonyx.dumpb`.

Dumping to a string:

>>> import jsonyx as json
>>> json.dumps(["foo", {"bar": ("baz", None, 1.0, 2)}])
'["foo", {"bar": ["baz", null, 1.0, 2]}]\n'

Dumping to bytes:

>>> import jsonyx as json
>>> json.dumpb("café")
b'"caf\xc3\xa9"\n'

Writing to standard output:

>>> import jsonyx as json
>>> json.dump('"foo\bar')
"\"foo\bar"
>>> json.dump("\\")
"\\"
>>> json.dump("\u20AC")
"€"

Writing to an open file:

>>> import jsonyx as json
>>> from io import StringIO
>>> io = StringIO()
>>> json.dump(["writer protocol"], io)
>>> io.getvalue()
'["writer protocol"]\n'

Writing to a file:

>>> import jsonyx as json
>>> from os.path import join
>>> from tempfile import TemporaryDirectory
>>> with TemporaryDirectory() as tmpdir:
...     filename = join(tmpdir, "file.json")
...     json.write(["filesystem API"], filename)
...     with open(filename, "r", encoding="utf-8") as fp:
...         fp.read()
...
'["filesystem API"]\n'

.. tip::

    - Use :class:`jsonyx.Encoder` directly for better performance.
    - Use :python:`stream=True` to write the output incrementally.

Compact encoding
^^^^^^^^^^^^^^^^

.. versionchanged:: 2.0 Replaced ``item_separator`` and ``key_separator`` with
    ``separators``.

>>> import jsonyx as json
>>> json.dumps({"a": 1, "b": 2, "c": 3}, end="", separators=(",", ":"))
'{"a":1,"b":2,"c":3}'

.. seealso:: :ref:`Using a more compact float formatter
    <compact_float_formatter>`

Pretty printing
^^^^^^^^^^^^^^^

.. versionchanged:: 2.0 Added ``indent_leaves`` and ``max_indent_level``.

>>> import jsonyx as json
>>> obj = {"foo": [[1, 2], [3, 4]], "bar": {"a": 1, "b": 2, "c": 3}}
>>> json.dump(obj, indent=4, indent_leaves=False)
{
    "foo": [
        [1, 2],
        [3, 4]
    ],
    "bar": {"a": 1, "b": 2, "c": 3}
}
>>> json.dump(obj, indent=4, max_indent_level=1)
{
    "foo": [[1, 2], [3, 4]],
    "bar": {"a": 1, "b": 2, "c": 3}
}

.. tip:: Use :python:`sort_keys=True` to sort the keys of objects.
.. seealso:: The built-in :mod:`pprint` module for pretty-printing arbitrary
    Python data structures.

Decoding JSON
^^^^^^^^^^^^^

Loading from a string or bytes:

>>> import jsonyx as json
>>> json.loads('{"foo": ["bar", null, 1.0, 2]}')
{'foo': ['bar', None, 1.0, 2]}
>>> json.loads(r'"\"foo\bar"')
'"foo\x08ar'
>>> json.loads(b'\x00"\x00f\x00o\x00o\x00"')
'foo'

Reading from an open file:

>>> import jsonyx as json
>>> from io import StringIO
>>> io = StringIO('["reader protocol"]')
>>> json.load(io)
['reader protocol']

Reading from a file:

>>> import jsonyx as json
>>> from os.path import join
>>> from tempfile import TemporaryDirectory
>>> with TemporaryDirectory() as tmpdir:
...     filename = join(tmpdir, "file.json")
...     with open(filename, "w", encoding="utf-8") as fp:
...         _ = fp.write('["filesystem API"]')
...     json.read(filename)
...
['filesystem API']

.. tip:: Use :class:`jsonyx.Decoder` directly for better performance.
.. note::

    - The input is not read incrementally, but in one-shot.
    - The encoding is detected using :func:`jsonyx.detect_encoding`.

Allowing non-standard numeric values
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

By default, :mod:`jsonyx` does not allow :javascript:`NaN`,
:javascript:`Infinity` or :javascript:`-Infinity`. To enable them, pass
:data:`jsonyx.allow.NAN_AND_INFINITY` to ``allow``:

>>> import jsonyx as json
>>> from math import inf, nan
>>> json.loads("[NaN, Infinity, -Infinity]", allow=json.allow.NAN_AND_INFINITY)
[nan, inf, -inf]
>>> json.dump([nan, inf, -inf], allow=json.allow.NAN_AND_INFINITY)
[NaN, Infinity, -Infinity]

Making a :doc:`patch </spec/jsonyx-patch>` from two Python objects
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. versionadded:: 2.0

>>> import jsonyx as json
>>> json.make_patch([1, 2, 3], [1, 3])
[{'op': 'del', 'path': '$[1]'}]

Applying a :doc:`patch </spec/jsonyx-patch>`
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. versionadded:: 2.0

>>> import jsonyx as json
>>> json.apply_patch([1, 2, 3], {"op": "del", "path": "$[1]"})
[1, 3]

.. tip::

    - A :ref:`filter` is more robust than an index.
    - Use :class:`jsonyx.Manipulator` directly for better performance.

Using the :program:`jsonyx` application
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. versionadded:: 2.0

.. code-block:: shell-session

    $ echo '{"foo": [1, 2, 3], "bar": {"a": 1, "b": 2, "c": 3}}' | jsonyx format \
    --indent 4 \
    --no-indent-leaves
    {
        "foo": [1, 2, 3],
        "bar": {"a": 1, "b": 2, "c": 3}
    }
    $ echo "{1.2: 3.4}" | jsonyx format > /dev/null
      File "<stdin>", line 1, column 2
        {1.2: 3.4}
         ^
    jsonyx.JSONSyntaxError: Expecting string

See :doc:`/api/index` and :doc:`/cli/index` for more details.
