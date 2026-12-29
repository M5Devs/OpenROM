# Translations & Localization in OpenROM

OpenROM's desktop UI uses Qt translations. The twelve canonical Qt Linguist
catalogs are in `gui/i18n/openrom_<locale>.ts`: English (`en`), Arabic (`ar`),
German (`de`), Spanish (`es`), French (`fr`), Italian (`it`), Japanese (`ja`),
Portuguese (`pt`), Russian (`ru`), Turkish (`tr`), Simplified Chinese (`zh`) and
Traditional Chinese (`zh_TW`). Crowdin syncs these Qt TS files. The German,
Italian, Russian and Turkish catalogs currently ship with the English source
text marked `type="unfinished"` and await translators.

## Contributing through Crowdin

Translate through the [OpenROM Crowdin project](https://crowdin.com/project/openrom).
Crowdin will open a pull request with the updated catalogs.

## Editing catalogs directly

Use Qt Linguist or edit the corresponding TS XML catalog. Keep message
identifiers aligned across all twelve locales and preserve placeholders such as
`%1`, `%2`, and `%n`. Do not translate product, format, tool, platform or
plugin/skin names such as `OpenROM`, `ROMeo`, `CHD`, `MAME`, `.orplug`, or
`.orskin`.

Check catalog parity before submitting:

```bash
python3 scripts/check_qt_translations.py
```

The check verifies that all catalogs contain the same 477 source strings and
matching placeholders. Build the Qt application to compile `.ts` files into
`.qm` catalogs with Qt LinguistTools. When Arabic is selected, the application
sets right-to-left layout automatically.
