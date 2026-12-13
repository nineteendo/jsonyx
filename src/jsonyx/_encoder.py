"""JSON encoder."""
from __future__ import annotations

__all__: list[str] = ["Encoder"]

import re
import sys
from io import StringIO
from pathlib import Path
from re import DOTALL, MULTILINE, VERBOSE, Match, Pattern, RegexFlag
from typing import TYPE_CHECKING, Any, Protocol, TypeVar

from jsonyx import TruncatedSyntaxError
from jsonyx.allow import NOTHING

if TYPE_CHECKING:
    from collections.abc import Callable, Container, ItemsView, Iterable
    from os import PathLike

    _T_contra = TypeVar("_T_contra", contravariant=True)

    class Writer(Protocol[_T_contra]):
        """Writer."""

        def write(self, s: _T_contra, /) -> object:
            """Write string."""

    Writer.__module__ = "io"
    _ClassInfo = type | tuple["_ClassInfo", ...]
    _Write = Callable[[str], Any]
    _Encoder = Callable[[object, _Write | None, bool], str]
    _Formatter = Callable[[object], str]
    _Hook = Callable[[Any], Any]
    _StrPath = PathLike[str] | str

if sys.version_info < (3, 15):
    # pylint: disable-next=W0622
    frozendict: _ClassInfo = ()

_ESCAPE_TABLE: dict[int, str] = {
    **{i: f"\\u{i:04x}" for i in range(0x20)},
    ord('"'): '\\"',
    ord("\\"): "\\\\",
    ord("\b"): "\\b",
    ord("\f"): "\\f",
    ord("\n"): "\\n",
    ord("\r"): "\\r",
    ord("\t"): "\\t",
}
_FLAGS: RegexFlag = VERBOSE | MULTILINE | DOTALL

_ASCII_ESCAPE_CHARS: Pattern[str] = re.compile(r"[\x7f-\U0010ffff]", _FLAGS)
_NUMBER: Pattern[str] = re.compile(r"""
    (-?0|-?[1-9][0-9]*) # integer
    (\.[0-9]+)?         # [frac]
    ([eE][-+]?[0-9]+)?  # [exp]
""", _FLAGS)

try:
    if not TYPE_CHECKING:
        from _jsonyx import make_encoder
except ImportError:
    def make_encoder(
        array_types: _ClassInfo,
        bool_types: _ClassInfo,
        float_formatter: _Formatter,
        float_types: _ClassInfo,
        hook: _Hook | None,  # type: ignore
        indent: str | None,
        int_formatter: _Formatter,
        int_types: _ClassInfo,
        object_types: _ClassInfo,
        str_types: _ClassInfo,
        end: str,
        item_separator: str,
        key_separator: str,
        long_item_separator: str,
        max_indent_level: int,
        allow_nan_and_infinity: bool,
        allow_non_str_keys: bool,
        allow_surrogates: bool,
        check_circular: bool,
        ensure_ascii: bool,
        indent_leaves: bool,
        quoted_keys: bool,
        skipkeys: bool,
        sort_keys: bool,
        trailing_comma: bool,
    ) -> _Encoder:
        """Make JSON encoder."""
        errors: str = "surrogatepass" if allow_surrogates else "strict"
        markers: set[int] | None = set() if check_circular else None
        if hook is None:
            def hook(obj: Any) -> Any:
                return obj

        if not ensure_ascii:
            def escape(s: str, latin1: bool) -> str:
                s = s.translate(_ESCAPE_TABLE)
                if latin1:
                    try:
                        s = s.encode(errors=errors).decode("latin-1")
                    except UnicodeEncodeError:
                        msg: str = "Surrogates are not allowed"
                        raise ValueError(msg) from None

                return s
        else:
            def replace(match: Match[str]) -> str:
                s: str = match.group()
                if (uni := ord(s)) >= 0x10000:
                    # surrogate pair
                    uni -= 0x10000
                    uni1: int = 0xd800 | ((uni >> 10) & 0x3ff)
                    uni2: int = 0xdc00 | (uni & 0x3ff)
                    return f"\\u{uni1:04x}\\u{uni2:04x}"

                if 0xd800 <= uni <= 0xdfff and not allow_surrogates:
                    msg: str = "Surrogates are not allowed"
                    raise ValueError(msg) from None

                return f"\\u{uni:04x}"

            # pylint: disable-next=W0613
            def escape(s: str, latin1: bool) -> str:  # ruff: ignore[ARG001]
                s = s.translate(_ESCAPE_TABLE)
                return _ASCII_ESCAPE_CHARS.sub(replace, s)

        def encode_number(s: str) -> str:
            if _NUMBER.fullmatch(s):
                return s

            if (s_lower := s.lower()) == "nan":
                s = "NaN"
            elif s_lower in {"inf", "infinity"}:
                s = "Infinity"
            elif s_lower in {"-inf", "-infinity"}:
                s = "-Infinity"
            else:
                msg: str = f"{s} is not a valid JSON number"
                raise ValueError(msg)

            if not allow_nan_and_infinity:
                msg = f"{s} is not allowed"
                raise ValueError(msg)

            return s

        def is_unindented(values: Iterable[Any], indent_level: int) -> bool:
            return indent_level >= max_indent_level or (
                not indent_leaves and not any(isinstance(hook(value), (
                    list, tuple, dict, frozendict, array_types, object_types,
                )) for value in values)
            )

        def write_sequence(
            seq: Any,
            write: _Write,
            latin1: bool,
            indent_level: int,
            old_indent: str,
        ) -> None:
            if markers is not None:
                if (markerid := id(seq)) in markers:
                    msg: str = "Unexpected circular reference"
                    raise ValueError(msg)

                markers.add(markerid)

            write("[")
            current_indent: str = old_indent
            if indent is None or is_unindented(seq, indent_level):
                indented: bool = False
                current_item_separator: str = long_item_separator
            else:
                indented = True
                indent_level += 1
                current_indent += indent
                current_item_separator = item_separator + current_indent

            first: bool = True
            for value in seq:
                if first:
                    first = False
                    if indented:
                        write(current_indent)
                else:
                    write(current_item_separator)

                try:
                    write_value(
                        value, write, latin1, indent_level, current_indent,
                    )
                except Exception as exc:
                    if (tb := exc.__traceback__) is not None:
                        exc.__traceback__ = tb.tb_next

                    raise

            if markers is not None:
                markers.remove(markerid)  # type: ignore

            if not first and indented:
                if trailing_comma:
                    write(item_separator)

                write(old_indent)

            write("]")

        def write_mapping(
            mapping: Any,
            write: _Write,
            latin1: bool,
            indent_level: int,
            old_indent: str,
        ) -> None:
            if markers is not None:
                if (markerid := id(mapping)) in markers:
                    msg: str = "Unexpected circular reference"
                    raise ValueError(msg)

                markers.add(markerid)

            write("{")
            current_indent: str = old_indent
            if indent is None or is_unindented(mapping.values(), indent_level):
                indented: bool = False
                current_item_separator: str = long_item_separator
            else:
                indented = True
                indent_level += 1
                current_indent += indent
                current_item_separator = item_separator + current_indent

            first: bool = True
            items: ItemsView[object, object] = mapping.items()
            for key, value in sorted(items) if sort_keys else items:
                key = hook(key)  # ruff: ignore[PLW2901]
                if isinstance(key, (str, str_types)):
                    s = str(key)
                else:
                    if key is None:
                        s = "null"
                    elif isinstance(key, (bool, bool_types)):
                        s = "true" if key else "false"
                    elif isinstance(key, (float, float_types)):
                        s = encode_number(float_formatter(key))
                    elif isinstance(key, (int, int_types)):
                        s = encode_number(int_formatter(key))
                    elif skipkeys:
                        continue
                    else:
                        msg = f"Keys must be str, not {type(key).__name__}"
                        raise TypeError(msg)

                    if not allow_non_str_keys:
                        if skipkeys:
                            continue

                        msg = "Non-string keys are not allowed"
                        raise TypeError(msg)

                if first:
                    first = False
                    if indented:
                        write(current_indent)
                else:
                    write(current_item_separator)

                if not quoted_keys and s.isidentifier() and (
                    not ensure_ascii or s.isascii()
                ):
                    if not ensure_ascii and latin1:
                        s = escape(s, latin1)

                    write(s)
                else:
                    write('"')
                    write(escape(s, latin1))
                    write('"')

                write(key_separator)
                try:
                    write_value(
                        value, write, latin1, indent_level, current_indent,
                    )
                except Exception as exc:
                    if (tb := exc.__traceback__) is not None:
                        exc.__traceback__ = tb.tb_next

                    raise

            if markers is not None:
                markers.remove(markerid)  # type: ignore

            if not first and indented:
                if trailing_comma:
                    write(item_separator)

                write(old_indent)

            write("}")

        def write_value(
            obj: object,
            write: _Write,
            latin1: bool,
            indent_level: int,
            current_indent: str,
        ) -> None:
            obj = hook(obj)
            if obj is None:
                write("null")
            elif isinstance(obj, (bool, bool_types)):
                write("true" if obj else "false")
            elif isinstance(obj, (str, str_types)):
                write('"')
                write(escape(str(obj), latin1))
                write('"')
            elif isinstance(obj, (float, float_types)):
                write(encode_number(float_formatter(obj)))
            elif isinstance(obj, (int, int_types)):
                write(encode_number(int_formatter(obj)))
            elif isinstance(obj, (list, tuple, array_types)):
                try:
                    write_sequence(
                        obj, write, latin1, indent_level, current_indent,
                    )
                except Exception as exc:
                    if (tb := exc.__traceback__) is not None:
                        exc.__traceback__ = tb.tb_next

                    raise
            elif isinstance(obj, (dict, frozendict, object_types)):
                try:
                    write_mapping(
                        obj, write, latin1, indent_level, current_indent,
                    )
                except Exception as exc:
                    if (tb := exc.__traceback__) is not None:
                        exc.__traceback__ = tb.tb_next

                    raise
            else:
                msg: str = f"{type(obj).__name__} is not JSON serializable"
                raise TypeError(msg)

        def encoder(obj: object, write: _Write | None, latin1: bool) -> str:
            io: StringIO = StringIO()
            if write is None:
                write = io.write

            try:
                write_value(obj, write, latin1, 0, "\n")
            finally:
                if markers is not None:
                    markers.clear()

            write(end)
            return io.getvalue()

        return encoder


class Encoder:
    """A configurable JSON encoder.

    .. versionchanged:: 2.0

        - Added ``commas``, ``indent_leaves``, ``max_indent_level``,
          ``quoted_keys`` and ``types``.
        - Allowed overriding serialization in subclasses of :class:`float` and
          :class:`int` (e.g. :class:`enum.Enum`).
        - Made :class:`tuple` serializable by default instead of
          :class:`decimal.Decimal`.
        - Replaced ``item_separator`` and ``key_separator`` with
          ``separators``.

    .. versionchanged:: 2.1 Added ``check_circular``, ``hook`` and
        ``skipkeys``.
    .. versionchanged:: 2.4

        - Added ``formatters``.
        - Allowed overriding serialization in subclasses of :class:`str` (e.g.
          :class:`enum.Enum`).
        - Made :class:`frozendict` serializable by default.

    .. versionchanged:: 2.5 Made :python:`check_circular=False` unnecessary in
        single threaded performance

    :param allow: the JSON deviations from :mod:`jsonyx.allow`
    :param check_circular: check for circular references
    :param commas: separate items by commas when indented
    :param hook: the :ref:`hook <encoding_hook>` used for transforming data
    :param end: the string to append at the end
    :param ensure_ascii: escape non-ASCII characters
    :param formatters: a dictionary of :ref:`formatters <formatters>`
    :param indent: the number of spaces or string to indent with
    :param indent_leaves: indent leaf objects and arrays
    :param max_indent_level: the level up to which to indent
    :param quoted_keys: quote keys which are :ref:`identifiers <identifiers>`
    :param separators: the item and key separator
    :param skipkeys: skip non-string keys
    :param sort_keys: sort the keys of objects
    :param trailing_comma: add a trailing comma when indented
    :param types: a dictionary of :ref:`additional types <additional_types>`

    .. note:: The item separator is automatically stripped when indented.
    .. warning:: Avoid specifying ABCs for ``types``, that is very slow.
    .. seealso:: :class:`jsonyx.Decoder` for deserialization.
    """

    def __init__(
        self,
        *,
        allow: Container[str] = NOTHING,
        check_circular: bool = True,
        commas: bool = True,
        hook: _Hook | None = None,
        end: str = "\n",
        ensure_ascii: bool = False,
        formatters: dict[str, _Formatter] | None = None,
        indent: int | str | None = None,
        indent_leaves: bool = True,
        max_indent_level: int | None = None,
        quoted_keys: bool = True,
        separators: tuple[str, str] = (", ", ": "),
        skipkeys: bool = False,
        sort_keys: bool = False,
        trailing_comma: bool = False,
        types: dict[str, _ClassInfo] | None = None,
    ) -> None:
        """Create a new JSON encoder."""
        allow_surrogates: bool = "surrogates" in allow
        long_item_separator, key_separator = separators
        if commas:
            item_separator: str = long_item_separator.rstrip()
        elif trailing_comma:
            msg: str = "not commas and trailing_comma are mutually exclusive"
            raise ValueError(msg)
        else:
            item_separator = ""

        if isinstance(indent, int):
            indent *= " "

        if max_indent_level is None:
            max_indent_level = sys.maxsize

        if formatters is None:
            formatters = {}

        if types is None:
            types = {}

        # pylint: disable-next=E0606
        self._encoder: _Encoder = make_encoder(
            types.get("array", ()), types.get("bool", ()),
            formatters.get("float", str), types.get("float", ()), hook, indent,
            formatters.get("int", str), types.get("int", ()),
            types.get("object", ()), types.get("str", ()), end,
            item_separator, key_separator, long_item_separator,
            max_indent_level, "nan_and_infinity" in allow,
            "non_str_keys" in allow, allow_surrogates, check_circular,
            ensure_ascii, indent_leaves, quoted_keys, skipkeys, sort_keys,
            trailing_comma,
        )
        self._errors: str = "surrogatepass" if allow_surrogates else "strict"

    def write(
        self,
        obj: object,
        filename: _StrPath,
        encoding: str = "utf-8",
        *,
        stream: bool = False,
    ) -> None:
        r"""Serialize a Python object to a JSON file.

        .. versionchanged:: 2.0 Added ``encoding``.
        .. versionchanged:: 2.7 Added ``stream``.

        :param obj: a Python object
        :param filename: the path to the JSON file
        :param encoding: the JSON encoding
        :param stream: write the output incrementally
        :raises OSError: if the file can't be opened
        :raises RecursionError: if the object is too deeply nested
        :raises TypeError: for unserializable values
        :raises TruncatedSyntaxError: when failing to encode the file
        :raises ValueError: for invalid values

        Example:
            >>> import jsonyx as json
            >>> from os.path import join
            >>> from tempfile import TemporaryDirectory
            >>> encoder = json.Encoder()
            >>> with TemporaryDirectory() as tmpdir:
            ...     filename = join(tmpdir, "file.json")
            ...     encoder.write(["filesystem API"], filename)
            ...     with open(filename, "r", encoding="utf-8") as fp:
            ...         fp.read()
            ...
            '["filesystem API"]\n'

        """
        if encoding == "utf-8":
            with Path(filename).open("w", -1, "latin-1") as fp:
                self.dump(obj, fp, stream=stream, latin1=True)
        else:
            with Path(filename).open("w", -1, encoding, self._errors) as fp:
                self.dump(obj, fp, stream=stream)

    def dump(
        self,
        obj: object,
        fp: Writer[str] | None = None,
        *,
        latin1: bool = False,
        stream: bool = False,
    ) -> None:
        r"""Serialize a Python object to an open JSON file.

        .. versionchanged:: 2.7 Added ``stream``.
        .. versionchanged:: 2.8 Added ``latin1``.

        :param obj: a Python object
        :param fp: an open JSON file
        :param latin1: write :python:`"latin-1"` encoded output
        :param stream: write the output incrementally
        :raises RecursionError: if the object is too deeply nested
        :raises TypeError: for unserializable values
        :raises TruncatedSyntaxError: when failing to write to the file
        :raises ValueError: for invalid values

        Example:
            Writing to standard output:

            >>> import jsonyx as json
            >>> encoder = json.Encoder()
            >>> encoder.dump('"foo\bar')
            "\"foo\bar"
            >>> encoder.dump("\\")
            "\\"
            >>> encoder.dump("\u20AC")
            "€"

            Writing to an open file:

            >>> import jsonyx as json
            >>> from io import StringIO
            >>> encoder = json.Encoder()
            >>> io = StringIO()
            >>> encoder.dump(["writer protocol"], io)
            >>> io.getvalue()
            '["writer protocol"]\n'

        """
        if fp is None:
            fp = sys.stdout  # Use sys.stdout to work with doctest

        try:
            if stream:
                self._encoder(obj, fp.write, latin1)  # type: ignore
            else:
                fp.write(self._encoder(obj, None, latin1))  # type: ignore
        except UnicodeEncodeError as exc:
            msg: str = f"(unicode error) {exc}"
            raise TruncatedSyntaxError(
                msg, "<string>", exc.object, exc.start, exc.end,
            ) from None

    def dumps(self, obj: object) -> str:
        r"""Serialize a Python object to a JSON string.

        :param obj: a Python object
        :raises RecursionError: if the object is too deeply nested
        :raises TypeError: for unserializable values
        :raises ValueError: for invalid values
        :return: a JSON string

        Example:
            >>> import jsonyx as json
            >>> encoder = json.Encoder()
            >>> encoder.dumps(["foo", {"bar": ("baz", None, 1.0, 2)}])
            '["foo", {"bar": ["baz", null, 1.0, 2]}]\n'

        """
        # ruff: ignore[FBT003]
        return self._encoder(obj, None, False)

    def dumpb(self, obj: object, encoding: str = "utf-8") -> bytes:
        r"""Serialize a Python object to JSON bytes.

        :param obj: a Python object
        :param encoding: the JSON encoding
        :raises RecursionError: if the object is too deeply nested
        :raises TypeError: for unserializable values
        :raises ValueError: for invalid values
        :return: JSON bytes

        Example:
            >>> import jsonyx as json
            >>> encoder = json.Encoder()
            >>> encoder.dumpb("café")
            b'"caf\xc3\xa9"\n'

        """
        if encoding == "utf-8":
            # ruff: ignore[FBT003]
            return self._encoder(obj, None, True).encode("latin-1")

        # ruff: ignore[FBT003]
        return self._encoder(obj, None, False).encode(encoding)


Encoder.__module__ = "jsonyx"
