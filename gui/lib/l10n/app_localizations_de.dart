// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for German (`de`).
class AppLocalizationsDe extends AppLocalizations {
  AppLocalizationsDe([String locale = 'de']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Universelle ROM-Konvertierungssuite';

  @override
  String get convertButton => 'Konvertieren';

  @override
  String convertButtonWithCount(int count) {
    return 'Konvertieren ($count Dateien)';
  }

  @override
  String get dropZoneHint => 'ROM-Dateien hierher ziehen';

  @override
  String get dropZoneSubHint => 'oder zum Durchsuchen klicken';

  @override
  String get settingsTitle => 'Konvertierungseinstellungen';

  @override
  String get outputFormat => 'Ausgabeformat';

  @override
  String get compressionLevel => 'Komprimierungsstufe';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Hoch';

  @override
  String get compressionMax => 'Maximal';

  @override
  String get postProcessing => 'Nachbearbeitung';

  @override
  String get verifyAfterConversion => 'Nach der Konvertierung prüfen';

  @override
  String get outputDestination => 'Ausgabeziel';

  @override
  String get browse => 'Durchsuchen';

  @override
  String get statusWaiting => 'Warten...';

  @override
  String get statusConverting => 'Konvertierung läuft...';

  @override
  String get statusDone => 'Fertig';

  @override
  String get statusFailed => 'Fehlgeschlagen';

  @override
  String get settingsScreen => 'Einstellungen';

  @override
  String get aboutScreen => 'Info';

  @override
  String get themeScreen => 'Designs';

  @override
  String get errorCoreNotFound => 'openrom-core fehlt im App-Ordner.';

  @override
  String get errorUnsupportedFormat =>
      'Dieses Dateiformat kann nicht in das gewählte Ausgabeformat konvertiert werden.';

  @override
  String get errorDiskSpace =>
      'Nicht genügend freier Speicherplatz für diese Konvertierung.';

  @override
  String get errorToolFailed =>
      'Das Konvertierungstool (chdman/maxcso) wurde unerwartet beendet.';

  @override
  String get errorConversionFailed =>
      'Die Konvertierung wurde vor dem Abschluss abgebrochen.';

  @override
  String get errorFileNotFound =>
      'Die Eingabedatei wurde verschoben oder gelöscht.';

  @override
  String get errorOutputDirNotFound =>
      'Der gewählte Ausgabeordner existiert nicht mehr.';

  @override
  String get errorPermissionDenied =>
      'OpenROM kann nicht in den Ausgabeordner schreiben.';

  @override
  String get errorCorruptedFile =>
      'Die Datei scheint beschädigt zu sein oder ist 0 Byte groß.';

  @override
  String get errorUnknown =>
      'Etwas ist schiefgelaufen. Möglicherweise ein Fehler im Programm.';

  @override
  String get errorDetailsLabel => 'Details';

  @override
  String get errorSandboxPermissionTitle => 'Flatpak-Berechtigung erforderlich';

  @override
  String get errorSandboxPermission =>
      'OpenROM kann diesen Pfad in der Flatpak-Sandbox nicht lesen. Zugriff auf diesen Ordner in Flatseal erteilen und erneut versuchen.';

  @override
  String get errorSandboxPermissionActionLabel => 'Flatseal öffnen';

  @override
  String get retryButton => 'Wiederholen';

  @override
  String get closeButton => 'Schließen';

  @override
  String get reportBugButton => 'Fehler melden';

  @override
  String get clearQueue => 'Warteschlange leeren';

  @override
  String get removeFile => 'Entfernen';

  @override
  String get openOutputFolder => 'Ausgabeordner öffnen';

  @override
  String get patcherTitle => 'ROM-Patcher';

  @override
  String get patcherRomFile => 'ROM-Datei';

  @override
  String get patcherPatchFile => 'Patch-Datei';

  @override
  String get patcherOutputFile => 'Ausgabedatei';

  @override
  String get patcherSameFolder => 'Gleicher Ordner wie ROM';

  @override
  String get patcherIgnoreChecksum => 'Prüfsummenfehler ignorieren';

  @override
  String get patcherApplyButton => 'Patch anwenden';

  @override
  String get patcherSuccess => 'Erfolgreich gepatcht!';

  @override
  String get patcherFormat => 'Format';

  @override
  String get patcherChecksumPassed => 'bestanden';

  @override
  String get patcherChecksumSkipped => 'übersprungen';

  @override
  String get patcherQueueTab => 'Patch-Warteschlange';

  @override
  String get patcherQueueAddPatch => 'Patch hinzufügen';

  @override
  String get patcherQueueEmpty =>
      'Patches hinzufügen, um sie der Reihe nach anzuwenden.';

  @override
  String get patcherQueueApplyButton => 'Warteschlange anwenden';

  @override
  String patcherQueueSuccess(int count) {
    return '$count Patches angewendet';
  }

  @override
  String get patcherQueueRemove => 'Entfernen';

  @override
  String get patcherQueueMoveUp => 'Nach oben';

  @override
  String get patcherQueueMoveDown => 'Nach unten';

  @override
  String get patcherQueueOverwrite => 'Ursprüngliche ROM überschreiben';

  @override
  String get patcherDropHint => 'ROM- und Patch-Dateien hierher ziehen';

  @override
  String get toolsTitle => 'Werkzeuge';

  @override
  String get compressorTitle => 'ROM-Kompressor';

  @override
  String get compressorAddFiles => 'Dateien hinzufügen';

  @override
  String get compressorAddFolder => 'Ordner hinzufügen';

  @override
  String get compressorOutputFormat => 'Ausgabeformat';

  @override
  String get compressorLevel => 'Komprimierungsstufe';

  @override
  String get compressorLevelFast => 'Schnell';

  @override
  String get compressorLevelNormal => 'Normal';

  @override
  String get compressorLevelUltra => 'Ultra';

  @override
  String get compressorDeleteSource => 'Quelle nach Abschluss löschen';

  @override
  String get compressorSameFolder => 'Gleicher Ordner wie Quelle';

  @override
  String compressorButton(int count) {
    return 'Komprimieren ($count Dateien)';
  }

  @override
  String get compressorSkipped => 'Übersprungen (bereits komprimiert)';

  @override
  String get m3uTitle => 'M3U-Generator';

  @override
  String get m3uDropHint => 'Disc-Dateien hierher ziehen';

  @override
  String get m3uOutputLabel => 'Ausgabeordner';

  @override
  String get m3uButton => 'M3U erzeugen';

  @override
  String m3uSuccess(String filename) {
    return 'Erstellt: $filename';
  }

  @override
  String get cueGeneratorTitle => 'CUE-Generator';

  @override
  String get cueGeneratorBinFile => 'BIN-Datei';

  @override
  String get cueGeneratorDetectedMode => 'Erkannter Modus';

  @override
  String get cueGeneratorButton => 'CUE erzeugen';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Erstellt: $filename';
  }

  @override
  String get binMergerTitle => 'BIN-Zusammenführung';

  @override
  String get binMergerCueFile => 'CUE-Datei (mehrspurig)';

  @override
  String binMergerDetected(int count) {
    return 'Erkannt: $count BIN-Dateien';
  }

  @override
  String get binMergerButton => 'BINs zusammenführen';

  @override
  String binMergerSuccess(String filename) {
    return 'Zusammengeführt: $filename';
  }

  @override
  String get headerRemoverTitle => 'Header-Entferner';

  @override
  String get headerRemoverSystem => 'System';

  @override
  String get headerRemoverFound => 'Header gefunden';

  @override
  String get headerRemoverNotFound => 'Kein Header gefunden';

  @override
  String get headerRemoverConfidence => 'Konfidenz';

  @override
  String get headerRemoverBackup => 'Backup behalten (.bak)';

  @override
  String get headerRemoverButton => 'Header entfernen';

  @override
  String headerRemoverSuccess(String filename) {
    return 'Saubere ROM: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Kein Copier-Header erkannt.';

  @override
  String get onlineFeaturesSection => 'Online-Funktionen';

  @override
  String get onlineFeaturesSub =>
      'Alle Funktionen sind optional. Ohne Zustimmung werden keine Daten erfasst.';

  @override
  String get autoUpdateTitle => 'Updates automatisch prüfen';

  @override
  String get autoUpdateSub =>
      'Prüft beim Start auf GitHub auf eine neuere Version';

  @override
  String get autoUpdateCheckNow => 'Jetzt prüfen';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Auf dem neuesten Stand ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Update verfügbar: v$version';
  }

  @override
  String get autoUpdateDownload => 'Herunterladen';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'RetroAchievements-Hash-Prüfung aktivieren';

  @override
  String get raEnabledSub => 'Prüft vor dem Laden, ob die ROM unterstützt wird';

  @override
  String get raUsername => 'Benutzername';

  @override
  String get raApiKey => 'API-Schlüssel';

  @override
  String get raApiKeyHint =>
      'Schlüssel unter retroachievements.org/settings abrufen';

  @override
  String get raHashChecking => 'Hash wird geprüft...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Unterstützt — $title ($count Erfolge)';
  }

  @override
  String get raHashNotFound => '⚠️ Nicht bei RetroAchievements gefunden';

  @override
  String get raSaveCredentials => 'Speichern';

  @override
  String get navPatch => 'Patch';

  @override
  String get navTools => 'Werkzeuge';

  @override
  String get navPlugins => 'Plugins';

  @override
  String get mediaTypeTitle => 'Unbekannter Medientyp';

  @override
  String mediaTypeBody(String file) {
    return 'Unbekannter Medientyp: Ist dieses Spiel eine CD oder DVD?\n\nDatei: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'Abbrechen';

  @override
  String get commonOk => 'OK';

  @override
  String get commonAdd => 'Hinzufügen';

  @override
  String get commonDone => 'Fertig';

  @override
  String get commonApply => 'Anwenden';

  @override
  String get commonRemove => 'Entfernen';

  @override
  String get commonInstall => 'Installieren';

  @override
  String get pluginsTabInstalled => 'Installierte Plugins 📦';

  @override
  String get pluginsTabStore => 'Plugin-Store 🌐🛒';

  @override
  String get pluginsTabStudio => 'Erstellen / Studio 🛠️';

  @override
  String get pluginsDropTitle => '.orplug-Archiv hierher ziehen';

  @override
  String get pluginsDropSubtitle =>
      'Eigene ROM-Tools, Erweiterungen und Formate installieren';

  @override
  String get pluginsBrowse => '.orplug-Datei auswählen';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Installierte Plugins ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Noch keine Plugins installiert';

  @override
  String get pluginsEmptyBody =>
      '.orplug-Paket oben ablegen oder Community-Plugins im Store entdecken.';

  @override
  String get pluginsUninstall => 'Deinstallieren';

  @override
  String get pluginsUninstallTitle => 'Plugin deinstallieren';

  @override
  String pluginsUninstallBody(String name, String id) {
    return '\"$name\" ($id) wirklich deinstallieren?';
  }

  @override
  String get pluginsInstallFailed => 'Installation fehlgeschlagen';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name ist bereits installiert';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name installiert';
  }

  @override
  String get storeTitle => 'Plugin-Marktplatz';

  @override
  String get storeRefresh => 'Katalog aktualisieren';

  @override
  String get storeSubtitleLive =>
      'Offizielle und Community-Plugins, live aus dem Store.';

  @override
  String get storeSubtitleCached =>
      'Letzter zwischengespeicherter Katalog. Zum Aktualisieren neu verbinden.';

  @override
  String get storeBadgeLive => 'Live';

  @override
  String get storeBadgeOffline => 'Offline';

  @override
  String get storeSearchHint => 'Plugins, Herausgeber, Routen suchen…';

  @override
  String get storeAll => 'Alle';

  @override
  String get storeOfflineTitle => 'ROMéo ist offline';

  @override
  String get storeEmptyTitle => 'Noch keine Plugins veröffentlicht';

  @override
  String get storeNoMatchTitle => 'Keine Plugins passen zu den Filtern';

  @override
  String get storeOfflineBody =>
      'Der Store ist nicht erreichbar und es gibt keine Kopie im Cache. Verbindung prüfen und aktualisieren.';

  @override
  String get storeEmptyBody =>
      'Schau bald wieder vorbei — neue Plugins erscheinen regelmäßig.';

  @override
  String get storeNoMatchBody =>
      'Anderen Suchbegriff oder eine andere Kategorie versuchen.';

  @override
  String get storeVerifiedPublisher => 'Verifizierter Herausgeber';

  @override
  String get storeInstalled => 'Installiert';

  @override
  String storeByPublisher(String name) {
    return 'von $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'Core ≥ $version';
  }

  @override
  String get deepLinkTitle => 'Plugin aus Link installieren?';

  @override
  String get deepLinkBody =>
      'Ein openrom://-Link möchte ein Plugin installieren. Vor dem Fortfahren prüfen.';

  @override
  String get deepLinkPlugin => 'Plugin';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Version';

  @override
  String get deepLinkPublisher => 'Herausgeber';

  @override
  String get deepLinkCategory => 'Kategorie';

  @override
  String get deepLinkRequiresCore => 'Benötigt Core';

  @override
  String get deepLinkVerified =>
      'Der Download wird vor der Installation gegen das veröffentlichte SHA-256 geprüft.';

  @override
  String get deepLinkNotFoundTitle => 'Plugin nicht gefunden';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Im Store-Katalog wurde kein Plugin mit der ID \"$id\" gefunden.';
  }

  @override
  String get studioTitle => 'Visuelles .orplug-Builder-Studio';

  @override
  String get studioIntro =>
      'Neues Plugin starten oder einen vorhandenen Projektordner öffnen.';

  @override
  String get studioNew => 'Neu';

  @override
  String get studioOpen => 'Öffnen';

  @override
  String get studioRescan => 'Projekt neu einlesen';

  @override
  String get studioIdentity => 'Identität';

  @override
  String get studioPluginId => 'Plugin-ID';

  @override
  String get studioDisplayName => 'Anzeigename';

  @override
  String get studioVersion => 'Version (SemVer)';

  @override
  String get studioMinCore => 'Minimale Core-Version';

  @override
  String get studioCategory => 'Kategorie';

  @override
  String get studioPublisher => 'Herausgeber';

  @override
  String get studioPublisherId => 'Herausgeber-ID';

  @override
  String get studioPublisherName => 'Name des Herausgebers';

  @override
  String get studioVerified => 'Verifiziert';

  @override
  String get studioVerifiedTip =>
      'Verifizierte Herausgeber erhalten das blaue Häkchen im Store';

  @override
  String get studioDescriptionRoutes => 'Beschreibung & Routen';

  @override
  String get studioDescription => 'Beschreibung';

  @override
  String get studioRouteHint => 'Route hinzufügen (z. B. ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Noch keine Routen.';

  @override
  String get studioBinaries => 'Binärdateien';

  @override
  String get studioBinariesHelp =>
      'Eine ausführbare Datei pro Plattform anhängen. SHA-256-Hashes werden beim Speichern oder Erstellen automatisch berechnet.';

  @override
  String get studioNotSet => 'nicht gesetzt';

  @override
  String get studioReplace => 'Ersetzen';

  @override
  String get studioExecutionArgs => 'Ausführungsargumente';

  @override
  String get studioPlaceholders =>
      'Platzhalter: bin (Programm) · in (Eingabe) · out (Ausgabe) · outdir (Ausgabeordner) · cue (CUE-Datei)';

  @override
  String get studioArgsTemplate => 'Argumentvorlage';

  @override
  String get studioBuild => 'Erstellen';

  @override
  String get studioSaveManifest => 'Manifest speichern';

  @override
  String get studioValidate => 'Prüfen';

  @override
  String get studioBuildPackage => '.orplug erstellen';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Letzter Build: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Marketplace-JSON kopieren';

  @override
  String get studioMarketplaceCopied => 'Marketplace-JSON kopiert';

  @override
  String get studioManifestValid => 'Manifest ist gültig';

  @override
  String get studioValidationIssues => 'Prüfprobleme';

  @override
  String get studioBuiltTitle => '.orplug erstellt';

  @override
  String get studioArchive => 'Archiv';

  @override
  String get studioSize => 'Größe';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes Byte';
  }

  @override
  String get studioMarketplaceEntry =>
      'Marketplace-Eintrag (in den Store-Katalog einfügen):';

  @override
  String get studioCopyJson => 'JSON kopieren';

  @override
  String get studioNewProjectTitle => 'Speicherort für das Plugin wählen';

  @override
  String get studioOpenProjectTitle => 'Plugin-Projektordner wählen';

  @override
  String get studioDefaultName => 'Mein Tool';

  @override
  String get themeEditorTitle => 'Design-Editor';

  @override
  String get themeThemeName => 'Designname';

  @override
  String get themePickWallpaper =>
      'Hintergrundbild wählen (GIF, PNG, JPG oder WebP)';

  @override
  String get themePickDropzone => 'Dropzone-Grafik wählen (GIF oder PNG)';

  @override
  String get themePickFont => 'UI-Schriftart wählen (TTF oder OTF)';

  @override
  String get themeImportSkinBundle => '.orskin-Paket importieren';

  @override
  String get themeExportSkinBundle => '.orskin-Paket exportieren';

  @override
  String get themeImportShort => '.orskin importieren';

  @override
  String get themeExportShort => '.orskin exportieren';

  @override
  String themeImportFailed(String error) {
    return 'Import fehlgeschlagen: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Export fehlgeschlagen: $error';
  }

  @override
  String themeImported(String name) {
    return 'Skin \"$name\" importiert';
  }

  @override
  String themeExported(String path) {
    return 'Exportiert nach $path';
  }

  @override
  String get themePickColor => 'Farbe wählen';

  @override
  String get themeHue => 'Farbton';

  @override
  String get themeSaturation => 'Sättigung';

  @override
  String get themeValue => 'Helligkeit';

  @override
  String get themeColors => 'Farben';

  @override
  String get themeBackground => 'Hintergrund';

  @override
  String get themeSurface => 'Oberfläche';

  @override
  String get themeAccent => 'Akzentfarbe';

  @override
  String get themeTextPrimary => 'Primärtext';

  @override
  String get themeTextSecondary => 'Sekundärtext';

  @override
  String get themeSidebarBg => 'Seitenleisten-Hintergrund';

  @override
  String get themeCardBg => 'Kartenhintergrund';

  @override
  String get themeTerminalBg => 'Terminal-Hintergrund';

  @override
  String get themeTerminalText => 'Terminaltext';

  @override
  String get themeGeometry => 'Skin-Geometrie & Hintergrundbild';

  @override
  String get themeCornerRadius => 'Eckenradius';

  @override
  String get themeWallpaperOpacity => 'Deckkraft des Hintergrundbilds';

  @override
  String get themeWallpaperBlur => 'Weichzeichnen des Hintergrundbilds';

  @override
  String get themeChooseWallpaper => 'Hintergrundbild wählen';

  @override
  String get themeChooseDropzone => 'Dropzone wählen';

  @override
  String get themeChooseFont => 'Schriftart wählen';

  @override
  String get themeSidebarTabs => 'Seitenleisten-Tabs';

  @override
  String get themeSidebarTabsHelp =>
      'Ein Tab abwählen, um es aus Seitenleiste und Navigation auszublenden.';

  @override
  String get themeSaveTheme => 'Design speichern';

  @override
  String get themeLivePreview => 'Live-Vorschau';

  @override
  String get settingsLanguage => 'Sprache';

  @override
  String get settingsAudioCodec => 'CD-Audiocodec (CHD)';

  @override
  String get settingsCodecFlac => 'Verlustfrei (FLAC) – empfohlen';

  @override
  String get settingsCodecVorbis => 'Maximale Komprimierung (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Führt chdman verify für neu erstellte CHD-Dateien aus';

  @override
  String get settingsSameFolder => 'Gleicher Ordner wie die Quelldatei';

  @override
  String get settingsSelectDir => 'Verzeichnis wählen...';

  @override
  String get settingsThemeSystem => 'System';

  @override
  String get settingsThemeLight => 'Hell';

  @override
  String get settingsThemeDark => 'Dunkel';

  @override
  String get settingsUpdateError => 'Fehler beim Prüfen auf Updates';

  @override
  String get settingsRaSaved => 'RetroAchievements-Zugangsdaten gespeichert';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Hasheous-Hash-Suche aktivieren';

  @override
  String get settingsHasheousSub =>
      'Identifiziert Spiele, indem der ROM-SHA-1 an hasheous.org übertragen wird. Standardmäßig aus; es wird nur der Datei-Hash gesendet.';

  @override
  String get batchTitle => 'Stapel abgeschlossen! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Insgesamt gespart: $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'Spielen',
      one: 'Spiel',
    );
    return '($percent Reduktion) bei $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'Dateien',
      one: 'Datei',
    );
    return 'Alle $count $_temp0 erfolgreich verarbeitet!';
  }

  @override
  String get batchAwesome => 'Super!';

  @override
  String get hasheousUnknown => 'Unbekannter Titel';

  @override
  String hasheousMore(int count) {
    return '+ $count weitere';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'Verifiziert in $source';
  }

  @override
  String get hasheousNoMatch =>
      'Kein Treffer in den Erhaltungsdatenbanken gefunden.';

  @override
  String get toolsTabCue => 'CUE-Editor';

  @override
  String get toolsTabRenamer => 'ROM-Umbenenner';

  @override
  String get toolsTab1g1r => '1G1R-Bereinigung';

  @override
  String get toolsTabHasher => 'ROM-Hash-Tool';

  @override
  String get toolsWatchTitle => 'Ordner überwachen';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'CRC32, MD5, SHA-1 und SHA-256 in einem einzigen Durchlauf berechnen.';

  @override
  String get toolsHasherDrop =>
      'ROM hierher ziehen oder zum Durchsuchen klicken';

  @override
  String get toolsChooseFile => 'Datei wählen';

  @override
  String get toolsComputeHashes => 'Hashes berechnen';

  @override
  String get toolsResults => 'Ergebnisse';

  @override
  String get toolsCopyAll => 'Alles kopieren';

  @override
  String get toolsFileSize => 'Dateigröße';

  @override
  String get toolsIdentifying => 'Wird erkannt…';

  @override
  String get toolsIdentifyGame => 'Spiel erkennen (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Sendet den SHA-1 der Datei an hasheous.org. In Einstellungen → Online-Funktionen aktivieren.';

  @override
  String get toolsWatchStopped => 'Überwachung gestoppt.';

  @override
  String get toolsWatchNeedFolders =>
      'Zuerst einen Eingabe- und einen Ausgabeordner wählen.';

  @override
  String get toolsChooseFolder => 'Ordner wählen…';

  @override
  String get toolsWatchIntro =>
      'ROMs automatisch konvertieren, sobald sie in einem Ordner eintreffen.';

  @override
  String get toolsInputFolder => 'Eingabeordner';

  @override
  String get toolsOutputFolder => 'Ausgabeordner';

  @override
  String get toolsTargetFormat => 'Zielformat';

  @override
  String get toolsDeleteSource => 'Quelle nach der Konvertierung löschen';

  @override
  String get toolsStopWatching => 'Überwachung stoppen';

  @override
  String get toolsStartWatching => 'Überwachung starten';

  @override
  String get toolsActive => 'Aktiv';

  @override
  String get toolsLiveLog => 'Live-Protokoll';

  @override
  String get toolsNoActivity => 'Noch keine Aktivität.';

  @override
  String themeSaved(String name) {
    return 'Design \"$name\" gespeichert!';
  }

  @override
  String get toolsClearCompleted => 'Abgeschlossene löschen';

  @override
  String get toolsOpenCue => '.cue öffnen';

  @override
  String get toolsSave => 'Speichern';

  @override
  String get toolsSelectMameDat => 'MAME-XML-/DAT-Datei wählen';

  @override
  String get toolsNoDatSelected => 'Kein DAT gewählt';

  @override
  String get toolsSelectArcadeRomsFolder => 'Arcade-ROM-Ordner wählen';

  @override
  String get toolsNoFolderSelected => 'Kein Ordner gewählt';

  @override
  String get toolsAuditArcadeCollection => 'Arcade-Sammlung prüfen';

  @override
  String get toolsArcadeIntro =>
      'Prüft Arcade-ROM-Sets gegen MAME XML / Logiqx DAT — prüft Chip-CRCs, BIOS-/Parent-Abhängigkeiten und CHD-Images.';

  @override
  String get toolsArcadeManagerTitle => 'Arcade-/MAME-Manager';

  @override
  String get toolsAuditingCollection => 'Sammlung wird geprüft…';

  @override
  String toolsAuditFailed(String error) {
    return 'Prüfung fehlgeschlagen: $error';
  }

  @override
  String get toolsSelectFolder => 'Ordner wählen';

  @override
  String get toolsImportDat => 'DAT importieren';

  @override
  String get toolsRomCollectionFolder => 'ROM-Sammlungsordner';

  @override
  String get toolsDatLibrary => 'DAT-Bibliothek';

  @override
  String get toolsRomFolder => 'ROM-Ordner';

  @override
  String get toolsScan => 'Scannen';

  @override
  String get toolsDryRun => 'Testlauf';

  @override
  String get toolsDryRunPreview => 'Testlauf / Vorschau';

  @override
  String get toolsNoDatsImported =>
      'Noch keine DATs importiert. Eine No-Intro- oder Redump-DAT importieren.';

  @override
  String get toolsRegionPriorityOrder => 'Regionspriorität';

  @override
  String get toolsDatImported => 'DAT erfolgreich importiert';

  @override
  String toolsImportFailed(String error) {
    return 'Import fehlgeschlagen: $error';
  }

  @override
  String get toolsScanning => 'Scannen...';

  @override
  String toolsScanFailed(String error) {
    return 'Scan fehlgeschlagen: $error';
  }

  @override
  String get toolsSimulating => 'Wird simuliert...';

  @override
  String get toolsRenaming => 'Wird umbenannt...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count Dateien würden umbenannt (Testlauf)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count Dateien erfolgreich umbenannt';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Umbenennen fehlgeschlagen: $error';
  }

  @override
  String get toolsPreviewRename => 'Umbenennen in der Vorschau';

  @override
  String get toolsRename => 'Umbenennen';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Ergebnisse: $matched zugeordnet · $unmatched nicht zugeordnet';
  }

  @override
  String get toolsMissingChdDisks => 'Fehlende CHD-Datenträger';

  @override
  String get toolsRequiredChdImage => 'erforderliches CHD-Image';

  @override
  String get settingsPerformance => 'Leistung';

  @override
  String get settingsSimdMode => 'SIMD-Modus (Turbo-CHD)';

  @override
  String get settingsSimdModeSub =>
      'CHD-Erstellung und -Extraktion mit einem SIMD-optimierten chdman-Build beschleunigen.';

  @override
  String get settingsSimdModeInfoTooltip => 'Über den SIMD-Modus';

  @override
  String get settingsSimdModeInfoBody =>
      'Der SIMD-Modus verwendet einen separaten chdman-simd-Build auf x86_64. Er fügt eine Triple-Buffer-Pipeline hinzu, die kommende CHD-Blöcke entpackt, während der aktuelle gehasht wird, zur Laufzeit verteiltes AVX2- und SHA-NI-Hashing, zlib-ng-Inflate sowie FLAC/LZMA-Tuning. Die CHD-Erstellung und -Extraktion sind in der Regel bis zu ~3x schneller, während die .chd-Ausgabe byte-identisch bleibt. CPUs ohne AVX2 oder SHA-NI verwenden automatisch optimierte SSE2-Pfade. Auf ARM64 oder wenn chdman-simd nicht installiert ist, fällt OpenROM automatisch auf das Standard-chdman zurück.';

  @override
  String get pluginRunAction => 'Ausführen';

  @override
  String get pluginRunning => 'Läuft...';

  @override
  String pluginRunSuccess(String name) {
    return '$name erfolgreich abgeschlossen';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Plugin-Aktion fehlgeschlagen: $error';
  }

  @override
  String get pluginTrustVerified => 'Verifizierter Herausgeber';

  @override
  String get pluginTrustScript =>
      'Skript-Plugin — führt Code auf diesem Gerät aus';

  @override
  String get pluginTrustUnverified => 'Nicht verifizierter Herausgeber';

  @override
  String get pluginUiTitle => 'Plugin';

  @override
  String get pluginUiDescription =>
      'Felder ausfüllen und eine Aktion ausführen.';

  @override
  String get pluginUiSelectFile => 'Datei wählen';

  @override
  String get pluginUiSelectFiles => 'Dateien wählen';

  @override
  String get pluginUiSaveFile => 'Ausgabedatei wählen';

  @override
  String get pluginUiSelectFolder => 'Ordner wählen';

  @override
  String get pluginUiOutputDir => 'Ausgabeordner';

  @override
  String get pluginUiChooseOption => 'Option wählen';

  @override
  String get pluginUiRequired => 'Erforderlich';

  @override
  String get pluginUiRun => 'Aktion ausführen';

  @override
  String get pluginUiNoUi => 'Dieses Plugin bietet keine Benutzeroberfläche.';

  @override
  String get pluginUiRequiredFields =>
      'Zuerst die erforderlichen Felder ausfüllen.';

  @override
  String get pluginUiLog => 'Ausgabe';

  @override
  String pluginUiExitCode(int code) {
    return 'Exit-Code: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Dieses Plugin führt ein Skript außerhalb der OpenROM-Sandbox aus. Nur vertrauenswürdige Plugins ausführen.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Nicht unterstütztes UI-Element: $type';
  }

  @override
  String get patcherOutputNaming => 'Ausgabenname';

  @override
  String get patcherNamingSuffix => 'Suffix (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Patch-Dateiname';

  @override
  String get patcherArchiveRom => 'Archivieren — die ROM wird direkt gepatcht';

  @override
  String get patcherBatchBuild => 'Stapel erstellen';

  @override
  String get patcherBatchHint => 'Einen Patch pro geänderter ROM erstellen';

  @override
  String get patcherBatchModified => 'Geänderte ROMs';

  @override
  String get patcherBatchAddFiles => 'Dateien hinzufügen';

  @override
  String get patcherBatchEmpty => 'Noch keine geänderten ROMs hinzugefügt.';

  @override
  String get patcherBatchOutputDir => 'Ausgabeordner';

  @override
  String get patcherBatchRun => 'Patches erstellen';

  @override
  String get patcherBatchResults => 'Stapelergebnisse';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Erstellt: $built • Fehlgeschlagen: $failed';
  }

  @override
  String get patcherAutoDetected => 'auto-detected';

  @override
  String get patcherSspWarning =>
      'SSP patches modify the BIN file directly. Make a backup copy before patching!';

  @override
  String get patcherOriginalRom => 'Original ROM (Source)';

  @override
  String get patcherModifiedRom => 'Modified ROM (Target)';

  @override
  String get patcherOutputPatchFile => 'Output Patch File';

  @override
  String get patcherCreateButton => 'Create Patch';

  @override
  String get patcherBuildTab => 'Build Patch';

  @override
  String get patcherBuildSuccess => 'Patch Created Successfully!';

  @override
  String get patcherSelectOutputFile => 'Select Output File';

  @override
  String get patcherSelectPatchOutputFile => 'Select Patch Output File';

  @override
  String get presetTitle => 'Emulator-Preset';

  @override
  String get presetNone => 'Keine';

  @override
  String get presetNoneDesc =>
      'Das in den Einstellungen gewählte Format verwenden.';

  @override
  String get presetAuto => 'Automatisch (bestes pro Konsole)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'PS2-Disc-Images -> CHD im DVD-Modus. Eine Datei pro Spiel, schnell in PCSX2 zu durchsuchen.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'PS1-Disc-Images -> CHD im CD-Modus. Multi-Disc-Spiele erhalten eine M3U-Playlist.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'PSP-ISOs -> CSO mit 2048-Byte-Blöcken für PPSSPP und PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'GameCube- und Wii-Images -> RVZ (zstd:5). Kleiner als ISO bei schnellem Laden.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Bestes Format pro Konsole, in EmuDeck/ES-DE-Ordner kopiert.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Bestes Format pro Konsole, in RetroDECK-Ordner kopiert.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Bestes Format pro Konsole, in Batocera-Ordner kopiert.';

  @override
  String get deleteSourceAfterConversion =>
      'Quelle nach der Konvertierung löschen';

  @override
  String get settingsDeleteSourceSub =>
      'Nur nach erfolgreicher Integritätsprüfung.';

  @override
  String get settingsDeleteSourceWarning =>
      'Warnung: Quelldateien werden dauerhaft gelöscht. Backups behalten.';

  @override
  String get syncTitle => 'Handheld-Synchronisierung';

  @override
  String get syncIntro =>
      'Nur die fehlenden Spiele konvertieren und auf eine SD-Karte oder ein Handheld kopieren. Vorhandene Zieldateien werden übersprungen.';

  @override
  String get syncSourceFolder => 'Quellordner';

  @override
  String get syncTargetFolder => 'Zielordner (SD-Karte)';

  @override
  String get syncFrontend => 'Ordnerstruktur';

  @override
  String get syncPreset => 'Preset';

  @override
  String get syncFrontendNone => 'Flach (keine Konsolenordner)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'RetroAchievements-Editionen bevorzugen';

  @override
  String get syncRaPreferredSub =>
      'Bei doppelten Titeln die Edition behalten, die RA erkennt.';

  @override
  String get syncVerifyAfter => 'Nach der Konvertierung prüfen';

  @override
  String get syncVerifyAfterSub =>
      'Prüft CHD-/nintool-Ausgabe und CSO-Daten vor dem Abschluss.';

  @override
  String get syncDeleteSource => 'Quelle nach der Synchronisierung löschen';

  @override
  String get syncDeleteSourceSub =>
      'Nur nach erfolgreicher Integritätsprüfung.';

  @override
  String get syncDeleteSourceWarning =>
      'Warnung: Quelldateien werden dauerhaft gelöscht. Backups behalten.';

  @override
  String get syncEstimate => 'Schätzen';

  @override
  String get syncStart => 'Synchronisierung starten';

  @override
  String get syncChooseFolders => 'Einen Quell- und einen Zielordner wählen.';

  @override
  String get syncPlanTitle => 'Synchronisierungsplan';

  @override
  String syncPlanScanned(String count) {
    return 'Gescannte Dateien: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Benötigt: $required - Frei: $free';
  }

  @override
  String get syncNotEnoughSpace =>
      'Nicht genügend freier Speicherplatz am Ziel.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Konvertiert: $converted - Kopiert: $copied - Übersprungen: $skipped - Fehlgeschlagen: $failed';
  }

  @override
  String get syncLastPlan => 'Letzte Schätzung';

  @override
  String get syncDeleteConfirmTitle => 'Quelldateien löschen?';

  @override
  String get syncDeleteConfirmBody =>
      'Quelldateien werden erst gelöscht, wenn jede Ausgabe die Prüfung besteht. Das kann nicht rückgängig gemacht werden.';

  @override
  String get syncDeleteConfirmAction => 'Quellen löschen';

  @override
  String get cancel => 'Abbrechen';

  @override
  String get close => 'Schließen';
}
