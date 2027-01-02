Changelog
=========

:mod:`jsonyx` uses a ``[major].[feature].[fix]`` versioning scheme, where:

- The **major** version increments for foundational changes or major overhauls,
- The **feature** version increments for new features or enhancements, and
- The **fix** version increments for bug or security fixes.

.. warning:: Breaking changes can occur in major and feature versions, so read
    the changelog before updating.

jsonyx 2.x
----------

jsonyx 2.9.0 (unreleased)
^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Add :envvar:`!REQUIRE_SPEEDUPS` to make the C extension required.

Improvements:
    - Sped up skipping whitespace during decoding
    - Sped up encoding a :class:`float` incrementally
    - Sped up encoding a :class:`int` incrementally on Python 3.15 and below
    - Sped up encoding and decoding a UCS1 :class:`str` with few escapes
    - Sped up decoding an :class:`int` with at most 19 digits

Breaking Changes:
    - Removed :exc:`!jsonyx.TruncatedSyntaxError`

jsonyx 2.8.0 (Dec 14, 2026)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

Improvements:
    - Sped up compact encoding
    - Sped up decoding a :class:`float` using
      `kolemannix/ffc.h <https://github.com/kolemannix/ffc.h>`_
    - Sped up encoding a :class:`float` using
      `nineteendo/zmij <https://github.com/nineteendo/zmij>`_
    - Sped up encoding a :class:`str` requiring escapes
    - Sped up encoding a signed 64-bit :class:`int` on Python 3.15 and below

jsonyx 2.7.0 (Dec 4, 2026)
^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Added ``stream`` to :func:`jsonyx.dump`, :func:`jsonyx.write` and
      :meth:`jsonyx.Encoder.dump`, :meth:`jsonyx.Encoder.write`

Improvements:
    - Sped up encoding a :class:`str` requiring no escapes

jsonyx 2.6.0 (Nov 27, 2026)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Added :json:`"count"` to the :ref:`assert` operation
    - Added support for comparing two relative paths in a :ref:`filter`
    - Added the :ref:`swap` operation:

      .. code-block:: diff

          -[
          -    {"op": "move", "from": "@.a", "to": "@.tmp"},
          -    {"op": "move", "from": "@.b", "to": "@.a"},
          -    {"op": "move", "from": "@.tmp", "to": "@.b"}
          -]
          +{"op": "swap", "left": "@.a", "right": "@.b"}

    - Allowed selecting multiple indices or properties for
      :ref:`absolute_query`:

      .. code-block:: diff

          -[{"op": "del", "path": "$.a"}, {"op": "del", "path": "$.b"}]
          +{"op": "del", "path": "$['a', 'b']"}

    - Made ``?`` expand slices like ``{@}`` in an :ref:`absolute_query`:

      .. code-block:: diff

          -{"op": "assert", "path": "$[::2]{@}", "expr": "@ == true"}
          +{"op": "assert", "path": "$[::2]?", "expr": "@ == true"}

Breaking Changes:
    - Replaced tilde escapes with quote doubling in a
      :ref:`query string <query_string>`:

      .. code-block:: diff

          -$['~'~~~'']
          +$['''~''']

Bug Fixes:
    - Fixed :issue:`94`: A condition on a sliced empty dict doesn't raise an
      error
    - Fixed :issue:`95`: Arrays can be extended with an iterable
    - Fixed :issue:`96`: Objects can be updated with an array of key/value
      pairs

jsonyx 2.5.0 (Oct 28, 2026)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Made :json:`"set"` the default paste mode for the :ref:`copy` and
      :ref:`move` operations:

      .. code-block:: diff

          -{"op": "copy", "mode": "set", "from": "@.a", "to": "@.b"}
          +{"op": "copy", "from": "@.a", "to": "@.b"}

    - Made :python:`check_circular=False` unnecessary in single threaded
      performance for :class:`jsonyx.Encoder`, :func:`jsonyx.dump`,
      :func:`jsonyx.dumps` and :func:`jsonyx.write`:

      .. code-block:: diff

           >>> import jsonyx as json
           >>> lst = []
           >>> lst.append(lst)
          ->>> json.dump(lst, check_circular=False)
          +>>> json.dump(lst)
           ValueError: Unexpected circular reference

Improvements:
    - Sped up encoding and decoding a :class:`float`
    - Sped up encoding an :class:`int` on Python 3.14 and above
    - Sped up decoding an :class:`int` with at most 19 digits

jsonyx 2.4.0 (Oct 6, 2026)
^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Added free threading support
    - Added ``formatters`` to :class:`jsonyx.Encoder`, :func:`jsonyx.dump`,
      :func:`jsonyx.dumps` and :func:`jsonyx.write`
    - Made :class:`frozendict` serializable by default:

      .. code-block:: diff

           >>> import jsonyx as json
          ->>> json.dump(frozendict({"a": 1, "b": 2, "c": 3}), types={"object": frozendict})
          +>>> json.dump(frozendict({"a": 1, "b": 2, "c": 3}))
           {"a": 1, "b": 2, "c": 3}

    - Combined :ref:`del` and :ref:`insert` operations in more situations for
      :func:`jsonyx.make_patch` and :program:`jsonyx diff`:

      .. code-block:: diff

           >>> import jsonyx as json
           >>> json.make_patch([0, 0], [1, 0])
          -[{'op': 'insert', 'path': '$[0]', 'value': 1}, {'op': 'del', 'path': '$[2]'}]
          +[{'op': 'set', 'path': '$[0]', 'value': 1}]

Breaking Changes:
    - Allowed overriding serialization in subclasses of :class:`str` (e.g.
      :class:`enum.Enum`):

      .. code-block:: diff

           >>> import jsonyx as json
           >>> import enum
          ->>> class MyEnum(str, enum.Enum):
          +>>> class MyEnum(str, enum.ReprEnum):
           ...     EMPTY = ""
           ... 
           >>> json.dump(MyEnum.EMPTY)
           ""

    - Removed :option:`!--use-decimal` (alias :option:`!-d`) from
      :program:`jsonyx diff`, :program:`jsonyx format` and
      :program:`jsonyx patch`
    - Removed ``use_decimal`` from :func:`jsonyx.apply_filter`,
      :func:`jsonyx.apply_patch`, :func:`jsonyx.load_query_value`,
      :func:`jsonyx.paste_values`, :func:`jsonyx.select_nodes`, and
      :class:`jsonyx.Manipulator`
    - Removed :class:`decimal.Decimal` support from :func:`jsonyx.make_patch`

Improvements:
    - Improved error messages
    - Replaced GPL-3.0 license with LGPL-3.0

Bug Fixes:
    - Fixed :issue:`python/cpython#142831`: Use-after-free in
      :func:`jsonyx.dumps` mapping iteration via re-entrant key encoder

jsonyx 2.3.0 (Apr 30, 2025)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

Improvements:
    - Sped up encoding a :class:`str` requiring no escapes

jsonyx 2.2.1 (Apr 21, 2025)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

Bug Fixes:
    - Fixed :issue:`33`: Performance regression compared to :mod:`json`
    - Fixed :issue:`36`: Fatal Python error: none_dealloc

jsonyx 2.2.0 (Mar 31, 2025)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

Breaking Changes:
    - Added ``cache_keys`` (default :python:`False` instead of :python:`True`)
      to :class:`jsonyx.Decoder`, :func:`jsonyx.load`, :func:`jsonyx.loads` and
      :func:`jsonyx.read`

jsonyx 2.1.0 (Mar 30, 2025)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Added ``check_circular``, ``hook`` and ``skipkeys`` to
      :class:`jsonyx.Encoder`, :func:`jsonyx.dump`, :func:`jsonyx.dumps` and
      :func:`jsonyx.write`

jsonyx 2.0.0 (Mar 27, 2025)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Added support for Python 3.8 and Python 3.9
    - Added ``commas``, ``indent_leaves``, ``max_indent_level``,
      ``quoted_keys`` and ``types`` to :class:`jsonyx.Encoder`,
      :func:`jsonyx.dump`, :func:`jsonyx.dumps` and :func:`jsonyx.write`
    - Added ``encoding`` to :func:`jsonyx.write` and
      :meth:`jsonyx.Encoder.write`
    - Added :option:`!--no-indent-leaves` (alias :option:`!-l`) to
      :program:`python -m jsonyx format`
    - Added :option:`!--max-indent-level` (alias :option:`!-L`) to
      :program:`python -m jsonyx format`
    - Added :option:`!--unquoted-keys` (alias :option:`!-q`) to
      :program:`python -m jsonyx format`
    - Added :option:`!--version` (alias :option:`!-v`) to
      :program:`python -m jsonyx`
    - Added :program:`jsonyx`
    - Added :program:`python -m jsonyx diff`
    - Added :program:`python -m jsonyx patch`
    - Added :func:`jsonyx.apply_filter`
    - Added :func:`jsonyx.apply_patch`
    - Added :func:`jsonyx.load_query_value`
    - Added :func:`jsonyx.make_patch`
    - Added :func:`jsonyx.paste_values`
    - Added :func:`jsonyx.select_nodes`
    - Added :class:`jsonyx.Manipulator`
    - Added :exc:`!jsonyx.TruncatedSyntaxError`
    - Made :class:`tuple` serializable by default

Breaking Changes:
    - Added :data:`jsonyx.allow.NON_STR_KEYS` (included in
      :data:`jsonyx.allow.EVERYTHING`):

      .. code-block:: diff

           >>> import jsonyx as json
          ->>> json.dump({1: 0}, allow=json.allow.EVERYTHING)
          +>>> json.dump({1: 0}, allow=json.allow.EVERYTHING - json.allow.NON_STR_KEYS)
           TypeError: Non-string keys are not allowed

    - Added :data:`jsonyx.allow.UNQUOTED_KEYS` (included in
      :data:`jsonyx.allow.EVERYTHING`):

      .. code-block:: diff

           >>> import jsonyx as json
           >>> s = '{key: "value"}'
          ->>> json.loads(s, allow=json.allow.EVERYTHING)
          +>>> json.loads(s, allow=json.allow.EVERYTHING - json.allow.UNQUOTED_KEYS)
           Traceback (most recent call last):
             File "<string>", line 1
               {key: "value"}
                ^^^
           jsonyx.JSONSyntaxError: Unquoted keys are not allowed

    - Allowed overriding serialization in subclasses of :class:`float` and
      :class:`int` (e.g. :class:`enum.Enum`):

      .. code-block:: diff

           >>> import jsonyx as json
           >>> import enum
          ->>> class MyEnum(int, enum.Enum):
          +>>> class MyEnum(int, enum.ReprEnum):
           ...     ZERO = 0
           ... 
           >>> json.dump(MyEnum.ZERO)
           0

    - Made :class:`decimal.Decimal` not serializable by default:

      .. code-block:: diff

           >>> import jsonyx as json
           >>> from decimal import Decimal
          ->>> json.dump(Decimal('1.1'))
          +>>> json.dump(Decimal('1.1'), types={"float": Decimal})
           1.1

    - Removed :data:`!jsonyx.allow.DUPLICATE_KEYS` (included in
      :data:`jsonyx.allow.EVERYTHING`):

      .. code-block:: diff

           >>> import jsonyx as json
          ->>> json.loads('{"a": 1, "a": 2, "a": 3}', allow=json.allow.DUPLICATE_KEYS)
          -{'a': 1, 'a': 2, 'a': 3}
          +>>> from multidict import MultiDict
          +>>> json.loads('{"a": 1, "a": 2, "a": 3}', hooks={"object": MultiDict})
          +<MultiDict('a': 1, 'a': 2, 'a': 3)>

      See :class:`multidict.MultiDict` for more information.

    - Removed :class:`!jsonyx.DuplicateKey`:

      .. code-block:: diff

          ->>> from jsonyx import DuplicateKey
          ->>> {"a": 1, DuplicateKey("a"): 2, DuplicateKey("a"): 3}
          -{'a': 1, 'a': 2, 'a': 3}
          +>>> from multidict import MultiDict
          +>>> MultiDict([('a', 1), ('a', 2), ('a', 3)])
          +<MultiDict('a': 1, 'a': 2, 'a': 3)>

      See :class:`multidict.MultiDict` for more information.

    - Removed :mod:`!jsonyx.tool`
    - Renamed :program:`python -m jsonyx` to :program:`python -m jsonyx format`
    - Replaced ``item_separator`` and ``key_separator`` with ``separators`` for
      :class:`jsonyx.Encoder`, :func:`jsonyx.dump`, :func:`jsonyx.dumps` and
      :func:`jsonyx.write`:

      .. code-block:: diff

           >>> import jsonyx as json
           >>> obj = {"a": 1, "b": 2, "c": 3}
          ->>> json.dumps(obj, end="", item_separator=",", key_separator=":")
          +>>> json.dumps(obj, end="", separators=(",", ":"))
           '{"a":1,"b":2,"c":3}'

    - Replaced ``use_decimal`` with ``hooks`` for :class:`jsonyx.Decoder`,
      :func:`jsonyx.load`, :func:`jsonyx.loads` and :func:`jsonyx.read`:

      .. code-block:: diff

           >>> import jsonyx as json
           >>> from decimal import Decimal
          ->>> json.loads("1.1", use_decimal=True)
          +>>> json.loads("1.1", hooks={"float": Decimal})
           Decimal('1.1')

Improvements:
    - Added cache for indentations in the JSON encoder
    - Improved documentation
    - Improved error messages

Bug Fixes:
    - Fixed :issue:`32`: Line comments continue until the end of file
    - Fixed :issue:`python/cpython#125660`: Python implementation of
      :func:`jsonyx.loads` accepts invalid unicode escapes
    - Fixed :issue:`python/cpython#125682`: Python implementation of
      :func:`jsonyx.loads` accepts non-ascii digits

jsonyx 1.x
----------

jsonyx 1.2.1 (Aug 3, 2024)
^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - First conda release

Bug Fixes:
    - Fixed :issue:`2`: Middle of error context is truncated incorrectly

jsonyx 1.2.0 (Aug 3, 2024)
^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
    - Added :option:`!output_filename`
    - Added :option:`!-a` as an alias to :option:`!--ensure-ascii`
    - Added :option:`!-c` as an alias to :option:`!--compact`
    - Added :option:`!-C` as an alias to :option:`!--no-commas`
    - Added :option:`!-d` as an alias to :option:`!--use-decimal`
    - Added :option:`!-i` as an alias to :option:`!--indent`
    - Added :option:`!-s` as an alias to :option:`!--sort-keys`
    - Added :option:`!-S` as an alias to :option:`!--nonstrict`
    - Added :option:`!-t` as an alias to :option:`!--trailing-comma`
    - Added :option:`!-T` as an alias to :option:`!--indent-tab`

jsonyx 1.1.0 (Aug 3, 2024)
^^^^^^^^^^^^^^^^^^^^^^^^^^

Breaking Changes:
    - Renamed :program:`python -m jsonyx.tool` to :program:`python -m jsonyx`

jsonyx 1.0.0 (Aug 3, 2024)
^^^^^^^^^^^^^^^^^^^^^^^^^^

New Features:
   - Initial release