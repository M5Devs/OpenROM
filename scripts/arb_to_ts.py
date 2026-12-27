#!/usr/bin/env python3
"""Convert the selected Flutter ARB catalogs to Qt Linguist TS catalogs."""

import argparse
import json
import re
import sys
from pathlib import Path
from xml.sax.saxutils import escape


ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT / "gui" / "lib" / "l10n"
OUTPUT_DIR = ROOT / "gui_qt" / "i18n"
LOCALES = ("en", "ar", "es", "fr", "ja", "pt", "zh", "zh_TW")


def catalog(path):
    with path.open(encoding="utf-8") as source:
        data = json.load(source)
    messages = {
        key: value for key, value in data.items()
        if not key.startswith("@") and isinstance(value, str)
    }
    metadata = {
        key[1:]: value for key, value in data.items()
        if key.startswith("@") and isinstance(value, dict)
    }
    return messages, metadata


def make_ts(locale, source_messages, target_messages, source_metadata,
            target_metadata):
    if source_messages.keys() != target_messages.keys():
        missing = sorted(source_messages.keys() - target_messages.keys())
        extra = sorted(target_messages.keys() - source_messages.keys())
        raise ValueError(f"{locale}: catalog keys differ (missing={missing}, extra={extra})")
    lines = [
        '<?xml version="1.0" encoding="utf-8"?>',
        f'<TS version="2.1" language="{locale}">',
        "  <context>",
        "    <name>OpenROM</name>",
    ]
    for key, source in source_messages.items():
        translation = target_messages[key]
        placeholders = source_metadata.get(key, {}).get("placeholders", {})
        translated_placeholders = target_metadata.get(key, {}).get(
            "placeholders", {}
        )
        if placeholders.keys() != translated_placeholders.keys():
            raise ValueError(f"{locale}:{key}: ARB placeholder metadata differs")
        for name in placeholders:
            token = "{" + name
            if token not in source or token not in translation:
                raise ValueError(f"{locale}:{key}: missing placeholder {token}")
        lines.extend((
            f'    <message id="{escape(key).replace(chr(34), "&quot;")}">',
            f"      <source>{escape(source)}</source>",
            f"      <translation>{escape(translation)}</translation>",
            f"      <extracomment>ARB key: {escape(key)}</extracomment>",
            "    </message>",
        ))
    lines.extend(("  </context>", "</TS>", ""))
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true",
                        help="fail if generated TS files are missing or stale")
    args = parser.parse_args()
    source_messages, source_metadata = catalog(SOURCE_DIR / "app_en.arb")
    errors = []
    for locale in LOCALES:
        target_messages, target_metadata = catalog(
            SOURCE_DIR / f"app_{locale}.arb"
        )
        generated = make_ts(
            locale, source_messages, target_messages,
            source_metadata, target_metadata
        )
        target = OUTPUT_DIR / f"openrom_{locale}.ts"
        if args.check:
            if (
                not target.is_file()
                or target.read_text(encoding="utf-8") != generated
            ):
                errors.append(str(target.relative_to(ROOT)))
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(generated, encoding="utf-8", newline="\n")
    if errors:
        print("Stale or missing Qt translations: " + ", ".join(errors), file=sys.stderr)
        return 1
    print(f"{len(LOCALES)} locales, {len(source_messages)} translated strings")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
