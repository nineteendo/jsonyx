"""JSON benchmark."""
from __future__ import annotations

__all__: list[str] = []

import json
import sys
from functools import partial
from math import inf
from statistics import geometric_mean
from timeit import timeit
from typing import TYPE_CHECKING, Any

import fastsimdjson  # type: ignore[import-not-found]
import rapidjson
import rjson
from tabulate import tabulate  # type: ignore[import-untyped]

if sys.version_info >= (3, 10):
    from test.support.import_helper import import_fresh_module  # type: ignore
else:
    from test.support import import_fresh_module


if not (
    (jsonyx := import_fresh_module("jsonyx", fresh=["_jsonyx"]))
    and (pyjsonyx := import_fresh_module("jsonyx", blocked=["_jsonyx"]))
):
    raise ImportError

if TYPE_CHECKING:
    from collections.abc import Callable

    _Func = Callable[[Any], Any]
    _StreamFunc = Callable[[Any, "_Writer"], Any]
    _Factory = Callable[[int], Any]


def _raw(
    obj: bytes | list[bytes],
    encoding: str = "utf-8",
    *,
    recursive: bool = False,
) -> bytes:
    if isinstance(obj, bytes):
        return '"'.encode(encoding) + obj + '"'.encode(encoding)

    if recursive:
        obj = [_raw(value) for value in obj]

    return (
        "[".encode(encoding)
        + ",".encode(encoding).join(obj)
        + "]".encode(encoding)
    )


_ENCODE_CASES: dict[str, _Factory] = {
    # characters
    "7-bit character": lambda n: "\u0020" * n,
    "8-bit character": lambda n: "\u0080" * n,
    "11-bit character": lambda n: "\u0100" * n,
    "16-bit character": lambda n: "\u0800" * n,
    "21-bit character": lambda n: "\U00010000" * n,

    # # copy characters
    # "copy 7-bit character": lambda n: '"' + "\u0020" * n,
    # "copy 8-bit character": lambda n: '"' + "\u0080" * n,
    # "copy 11-bit character": lambda n: '"' + "\u0100" * n,
    # "copy 16-bit character": lambda n: '"' + "\u0800" * n,
    # "copy 21-bit character": lambda n: '"' + "\U00010000" * n,

    # # mixed-width characters
    # "7-in-16-bit character": lambda n: ["\u0020" * n, "\u0100"],
    # "7-in-32-bit character": lambda n: ["\u0020" * n, "\U00010000"],
    # "11-in-32-bit character": lambda n: ["\u0100" * n, "\U00010000"],
    # "16-in-32-bit character": lambda n: ["\u0800" * n, "\U00010000"],

    # # escapes
    # "double quote escape": lambda n: '"' * n,
    # "backslash escape": lambda n: "\\" * n,
    # "character escape": lambda n: "\b" * n,
    # "7-bit escape": lambda n: "\u0000" * n,

    # # constants
    # "null": lambda n: [None] * n,
    # "boolean": lambda n: [False] * n,

    # # strings
    # "empty string": lambda n: [""] * n,

    # # floats
    # "zero float": lambda n: [0.0] * n,
    # "fixed-point float": lambda n: [1.0] * n,
    # "scientific float": lambda n: [1e-05] * n,
    # "minimum float": lambda n: [5e-324] * n,
    # "maximum float": lambda n: [1.7976931348623157e+308] * n,

    # # integers
    # "zero integer": lambda n: [0] * n,
    # "32-bit (+) integer": lambda n: [999999999] * n,
    # "32-bit (-) integer": lambda n: [-999999999] * n,
    # "64-bit (+) integer": lambda n: [999999999999999999] * n,
    # "64-bit (-) integer": lambda n: [-999999999999999999] * n,
    # ">64-bit (+) integer": lambda n: [99999999999999999999] * n,
    # ">64-bit (-) integer": lambda n: [-99999999999999999999] * n,

    # # lists
    # "empty list": lambda n: [[]] * n,  # type: ignore
    # "non-empty list": lambda n: [[None]] * n,

    # # dictionaries
    # "empty dictionary": lambda n: [{}] * n,  # type: ignore
    # "non-empty dictionary": lambda n: [{"": None}] * n,
}
_DECODE_CASES: dict[str, _Factory] = {
    # # whitespace
    # "outer space": lambda n: b" " * n + b"null",
    # "inner space": lambda n: b"[" + b" " * n + b"]",

    # characters
    "7-bit character": lambda n: _raw(b"\x20" * n),
    "8-bit character": lambda n: _raw(b"\xc2\x80" * n),
    "11-bit character": lambda n: _raw(b"\xc4\x80" * n),
    "16-bit character": lambda n: _raw(b"\xe0\xa0\x80" * n),
    "21-bit character": lambda n: _raw(b"\xf0\x90\x80\x80" * n),

    # # copy characters
    # "copy 7-bit character": lambda n: _raw(rb"\"" + b"\x20" * n),
    # "copy 8-bit character": lambda n: _raw(rb"\"" + b"\xc2\x80" * n),
    # "copy 11-bit character": lambda n: _raw(rb"\"" + b"\xc4\x80" * n),
    # "copy 16-bit character": lambda n: _raw(rb"\"" + b"\xe0\xa0\x80" * n),
    # "copy 21-bit character": lambda n: _raw(rb"\"" + b"\xf0\x90\x80\x80" * n),

    # # mixed-width characters
    # "7-in-16-bit character": lambda n: _raw(
    #     [b"\x20" * n, b"\xc4\x80"], recursive=True,
    # ),
    # "7-in-32-bit character": lambda n: _raw(
    #     [b"\x20" * n, b"\xf0\x90\x80\x80"], recursive=True,
    # ),
    # "11-in-32-bit character": lambda n: _raw(
    #     [b"\xc4\x80" * n, b"\xf0\x90\x80\x80"], recursive=True,
    # ),
    # "16-in-32-bit character": lambda n: _raw(
    #     [b"\xe0\xa0\x80" * n, b"\xf0\x90\x80\x80"], recursive=True,
    # ),

    # # non utf-8 encoding
    # "utf-8-sig character": lambda n: b"\xef\xbb\xbf" + _raw(b"\x20" * n),
    # "utf-16le character": lambda n: _raw(b"\x00\x01" * n, "utf-16le"),
    # "utf-16be character": lambda n: _raw(b"\x01\x00" * n, "utf-16be"),
    # "utf-32le character": lambda n: _raw(b"\x00\x00\x01\x00" * n, "utf-32le"),
    # "utf-32be character": lambda n: _raw(b"\x00\x01\x00\x00" * n, "utf-32be"),

    # # escapes
    # "double quote escape": lambda n: _raw(rb"\"" * n),
    # "backslash escape": lambda n: _raw(rb"\\" * n),
    # "character escape": lambda n: _raw(rb"\b" * n),
    # "7-bit escape": lambda n: _raw(rb"\u0000" * n),
    # "8-bit escape": lambda n: _raw(rb"\u0080" * n),
    # "11-bit escape": lambda n: _raw(rb"\u0100" * n),
    # "16-bit escape": lambda n: _raw(rb"\u0800" * n),
    # "21-bit escape": lambda n: _raw(rb"\ud800\udc00" * n),

    # # constants
    # "null": lambda n: _raw([b"null"] * n),
    # "boolean": lambda n: _raw([b"false"] * n),

    # # strings
    # "empty string": lambda n: _raw([b'""'] * n),

    # # floats
    # "zero float": lambda n: _raw([b"0.0"] * n),
    # "fixed-point float": lambda n: _raw([b"1.0"] * n),
    # "scientific float": lambda n: _raw([b"1e-05"] * n),
    # "minimum float": lambda n: _raw([b"5e-324"] * n),
    # "<minimum float": lambda n: _raw([b"2e-324"] * n),
    # "maximum float": lambda n: _raw([b"1.7976931348623157e+308"] * n),
    # ">maximum float": lambda n: _raw([b"1.7976931348623159e+308"] * n),

    # # integers
    # "zero integer": lambda n: _raw([b"0"] * n),
    # "32-bit (+) integer": lambda n: _raw([b"999999999"] * n),
    # "32-bit (-) integer": lambda n: _raw([b"-999999999"] * n),
    # "64-bit (+) integer": lambda n: _raw([b"9999999999999999999"] * n),
    # "64-bit (-) integer": lambda n: _raw([b"-9999999999999999999"] * n),
    # ">64-bit (+) integer": lambda n: _raw([b"99999999999999999999"] * n),
    # ">64-bit (-) integer": lambda n: _raw([b"-99999999999999999999"] * n),

    # # lists
    # "empty list": lambda n: _raw([b"[]"] * n),
    # "non-empty list": lambda n: _raw([b"[null]"] * n),

    # # dictionaries
    # "empty dictionary": lambda n: _raw([b"{}"] * n),
    # "non-empty dictionary": lambda n: _raw([b'{"":null}'] * n),
}


def _make_dumpb(func: _Func) -> _Func:
    return lambda obj: func(obj).encode()


class _Writer:
    encoding: None = None  # make rapidjson write strings

    def write(self, chunk: str) -> None:
        """Discard chunk."""


def _make_writer(func: _StreamFunc, **kwargs: Any) -> _Func:
    return lambda obj: func(obj, _Writer(), **kwargs)


def _make_loadb(func: _Func, encodings: set[str]) -> _Func:
    def loadb(s: Any) -> Any:
        encoding: str = jsonyx.detect_encoding(s)  # type: ignore
        if encoding not in encodings:
            s = s.decode(encoding)

        return func(s)

    return loadb


_ENCODE_FUNCS: dict[str, _Func] = {
    "json": _make_dumpb(
        json.JSONEncoder(ensure_ascii=False, separators=(",", ":")).encode,
    ),
    "jsonyx": _make_dumpb(jsonyx.Encoder(end="", separators=(",", ":")).dumps),
    "pyjsonyx": _make_dumpb(
        pyjsonyx.Encoder(end="", separators=(",", ":")).dumps,
    ),
    # pylint: disable-next=I1101
    "fastsimdjson": fastsimdjson.dumpb,
    # pylint: disable-next=E1101
    "rjson": rjson.dumps,
}
_STREAM_FUNCS: dict[str, _Func] = {
    "json": _make_writer(json.dump, ensure_ascii=False, separators=(",", ":")),
    "jsonyx": _make_writer(
        jsonyx.Encoder(end="", separators=(",", ":")).dump, stream=True,
    ),
    "pyjsonyx": _make_writer(
        pyjsonyx.Encoder(end="", separators=(",", ":")).dump, stream=True,
    ),
    "fastsimdjson": _make_writer(  # pylint: disable-next=I1101
        fastsimdjson.dump, ensure_ascii=False, separators=(",", ":"),
    ),
    "rapidjson": _make_writer(  # pylint: disable-next=I1101
        rapidjson.Encoder(ensure_ascii=False),  # type: ignore
    ),
}
_DECODE_FUNCS: dict[str, _Func] = {
    "json": json.loads,
    "jsonyx": jsonyx.Decoder().loads,
    "pyjsonyx": pyjsonyx.Decoder().loads,
    # pylint: disable-next=I1101
    "fastsimdjson": _make_loadb(fastsimdjson.loads, {"utf-8", "utf-8-sig"}),
    # pylint: disable-next=E1101
    "rjson": _make_loadb(rjson.loads, {"utf-8"}),
}


def _run_benchmark(
    cases: dict[str, _Factory], funcs: dict[str, _Func],
) -> None:
    all_times: dict[str, dict[str, float]] = {}
    rows: list[list[str]] = []
    speedups: list[float] = []
    for case, make_obj in cases.items():
        times: dict[str, float] = {}
        for lib, func in funcs.items():
            print(end=".", flush=True)
            try:
                n: int = 1
                while True:
                    if (timing := timeit(
                        partial(func, make_obj(n)), number=1,
                    )) >= 0.04 or n >= 2 ** 26:
                        times[lib] = min(timing, *[
                            # use fresh objects to prevent utf-8 caching
                            timeit(partial(func, make_obj(n)), number=1)
                            for _ in range(4)
                        ]) / n
                        break

                    n *= 2
            except (ValueError, TypeError):
                times[lib] = inf

        all_times[case] = times

    all_times["geometric mean"] = {lib: geometric_mean(
        times[lib] for times in all_times.values() if inf not in times.values()
    ) for lib in funcs}
    for case, times in all_times.items():
        speedups.append(times["pyjsonyx"] / times["jsonyx"])
        del times["pyjsonyx"]
        fastest_time: float = min(times.values())
        row: list[str] = [case]
        row.extend(f"{time / fastest_time:.02f}x" for time in times.values())
        row.append(f"{1e9 * fastest_time:.02f} ns")
        rows.append(row)

    del funcs["pyjsonyx"]
    headers: list[str] = ["case", *funcs.keys(), "fastest\xa0time"]
    colalign: list[str] = ["left"] + ["right"] * (len(funcs) + 1)
    print()
    print(tabulate(rows, headers, "rst", colalign=colalign))
    print(f"max speedup: {max(speedups):.02f}x")


if __name__ == "__main__":
    print(f"Python {sys.version}")
    _run_benchmark(_ENCODE_CASES, _ENCODE_FUNCS)
    _run_benchmark(_ENCODE_CASES, _STREAM_FUNCS)
    _run_benchmark(_DECODE_CASES, _DECODE_FUNCS)
