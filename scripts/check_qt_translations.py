#!/usr/bin/env python3
"""Validate the canonical Qt Linguist catalogs and placeholder parity."""

import sys
import re
import xml.etree.ElementTree as ET
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
CATALOG_DIR = ROOT / "gui" / "i18n"
LOCALES = ("en", "ar", "es", "fr", "ja", "pt", "zh", "zh_TW")
EXPECTED_MESSAGES = 453


def parse_catalog(locale):
    path = CATALOG_DIR / f"openrom_{locale}.ts"
    root = ET.parse(path).getroot()
    messages = {}
    for message in root.findall(".//message"):
        key = message.get("id")
        source = message.findtext("source", default="")
        translation = message.findtext("translation", default="")
        if not key or key in messages:
            raise ValueError(f"{path}: missing or duplicate message id {key!r}")
        if not source or not translation:
            raise ValueError(f"{path}: message {key} has empty source/translation")
        messages[key] = (source, translation)
    return messages


def placeholders(text):
    found = set()
    index = 0
    selector = re.compile(
        r"\{([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(?:plural|select|selectordinal)\s*,"
    )
    simple = re.compile(r"\{([A-Za-z_][A-Za-z0-9_]*)\}")
    while index < len(text):
        if text[index] != "{":
            index += 1
            continue
        match = selector.match(text, index)
        if match:
            found.add("{" + match.group(1) + "}")
            depth = 1
            index = match.end()
            while index < len(text) and depth:
                if text[index] == "{":
                    depth += 1
                elif text[index] == "}":
                    depth -= 1
                index += 1
            continue
        match = simple.match(text, index)
        if match:
            found.add(match.group(0))
            index = match.end()
        else:
            index += 1
    return found


def main():
    try:
        catalogs = {locale: parse_catalog(locale) for locale in LOCALES}
        source = catalogs["en"]
        if len(source) != EXPECTED_MESSAGES:
            raise ValueError(
                f"English catalog has {len(source)} messages; expected {EXPECTED_MESSAGES}"
            )
        for locale, messages in catalogs.items():
            if messages.keys() != source.keys():
                missing = sorted(source.keys() - messages.keys())
                extra = sorted(messages.keys() - source.keys())
                raise ValueError(
                    f"{locale}: catalog keys differ (missing={missing}, extra={extra})"
                )
            for key, (english, translated) in messages.items():
                expected = placeholders(english)
                found = placeholders(translated)
                if expected != found:
                    raise ValueError(
                        f"{locale}:{key}: placeholder mismatch "
                        f"(expected={sorted(expected)}, found={sorted(found)})"
                    )
        print(f"{len(LOCALES)} locales, {len(source)} translated strings")
        return 0
    except (OSError, ET.ParseError, ValueError) as error:
        print(f"Qt translation validation failed: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
