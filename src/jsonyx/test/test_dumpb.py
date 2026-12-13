"""JSON write tests."""
from __future__ import annotations

__all__: list[str] = []

from typing import TYPE_CHECKING

import pytest

from jsonyx.allow import SURROGATES

if TYPE_CHECKING:
    from types import ModuleType


def test_value(json: ModuleType) -> None:
    """Test JSON value."""
    assert json.dumpb(0, end="").decode() == "0"


# ruff: ignore[PT014]
@pytest.mark.parametrize("s", ["\ud800", "\ud800$", "\udf48"])
def test_surrogates(json: ModuleType, s: str) -> None:
    """Test surrogates."""
    b: bytes = json.dumpb(s, allow=SURROGATES, end="")
    assert b.decode(errors="surrogatepass") == f'"{s}"'


# ruff: ignore[PT014]
@pytest.mark.parametrize("s", ["\ud800", "\ud800$", "\udf48"])
def test_surrogates_if_not_allowed(json: ModuleType, s: str) -> None:
    """Test surrogates."""
    with pytest.raises(ValueError, match="Surrogates are not allowed"):
        json.dumpb(s)


def test_encoding(json: ModuleType) -> None:
    """Test encoding."""
    b: bytes = json.dumpb(0, end="", encoding="utf-8-sig")
    assert b.decode("utf-8-sig") == "0"
