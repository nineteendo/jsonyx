"""JSON dump tests."""
from __future__ import annotations

__all__: list[str] = []

from contextlib import redirect_stdout
from io import StringIO
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from types import ModuleType


class _Writer:
    def __init__(self) -> None:
        self.chunks: list[str] = []

    def write(self, chunk: str) -> None:
        """Write chunk."""
        self.chunks.append(chunk)


def test_file(json: ModuleType) -> None:
    """Test write to file."""
    io: StringIO = StringIO()
    json.dump(0, io, end="")
    assert io.getvalue() == "0"


def test_stdout(json: ModuleType) -> None:
    """Test write to stdout."""
    with redirect_stdout(StringIO()) as io:
        json.dump(0, end="")
        assert io.getvalue() == "0"


def test_default_stream(json: ModuleType) -> None:
    """Test default streaming."""
    writer: _Writer = _Writer()
    json.dump([], writer, end="")
    assert writer.chunks == ["[]"]


def test_stream(json: ModuleType) -> None:
    """Test streaming."""
    writer: _Writer = _Writer()
    json.dump([], writer, end="", stream=True)
    assert writer.chunks == ["[", "]", ""]
