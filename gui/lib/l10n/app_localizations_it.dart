// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Italian (`it`).
class AppLocalizationsIt extends AppLocalizations {
  AppLocalizationsIt([String locale = 'it']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Suite universale di conversione ROM';

  @override
  String get convertButton => 'Converti';

  @override
  String convertButtonWithCount(int count) {
    return 'Converti ($count file)';
  }

  @override
  String get dropZoneHint => 'Trascina qui i file ROM';

  @override
  String get dropZoneSubHint => 'oppure fai clic per sfogliare';

  @override
  String get settingsTitle => 'Impostazioni di conversione';

  @override
  String get outputFormat => 'Formato di output';

  @override
  String get compressionLevel => 'Livello di compressione';

  @override
  String get compressionNormal => 'Normale';

  @override
  String get compressionHigh => 'Alto';

  @override
  String get compressionMax => 'Massimo';

  @override
  String get postProcessing => 'Post-elaborazione';

  @override
  String get verifyAfterConversion => 'Verifica dopo la conversione';

  @override
  String get outputDestination => 'Destinazione di output';

  @override
  String get browse => 'Sfoglia';

  @override
  String get statusWaiting => 'In attesa...';

  @override
  String get statusConverting => 'Conversione in corso...';

  @override
  String get statusDone => 'Fatto';

  @override
  String get statusFailed => 'Non riuscito';

  @override
  String get settingsScreen => 'Impostazioni';

  @override
  String get aboutScreen => 'Informazioni';

  @override
  String get themeScreen => 'Temi';

  @override
  String get errorCoreNotFound =>
      'openrom-core manca dalla cartella dell\'app.';

  @override
  String get errorUnsupportedFormat =>
      'Questo formato non può essere convertito nel formato di output selezionato.';

  @override
  String get errorDiskSpace =>
      'Spazio libero insufficiente per completare questa conversione.';

  @override
  String get errorToolFailed =>
      'Lo strumento di conversione (chdman/maxcso) è terminato in modo imprevisto.';

  @override
  String get errorConversionFailed =>
      'La conversione si è interrotta prima di completarsi.';

  @override
  String get errorFileNotFound =>
      'Il file di input è stato spostato o eliminato.';

  @override
  String get errorOutputDirNotFound =>
      'La cartella di output selezionata non esiste più.';

  @override
  String get errorPermissionDenied =>
      'OpenROM non può scrivere nella cartella di output.';

  @override
  String get errorCorruptedFile => 'Il file sembra danneggiato o è di 0 byte.';

  @override
  String get errorUnknown =>
      'Si è verificato un errore. Potrebbe essere un bug.';

  @override
  String get errorDetailsLabel => 'Dettagli';

  @override
  String get errorSandboxPermissionTitle => 'Autorizzazione Flatpak necessaria';

  @override
  String get errorSandboxPermission =>
      'OpenROM non può leggere questo percorso nella sandbox Flatpak. Concedi l\'accesso a questa cartella in Flatseal e riprova.';

  @override
  String get errorSandboxPermissionActionLabel => 'Apri Flatseal';

  @override
  String get retryButton => 'Riprova';

  @override
  String get closeButton => 'Chiudi';

  @override
  String get reportBugButton => 'Segnala un bug';

  @override
  String get clearQueue => 'Svuota coda';

  @override
  String get removeFile => 'Rimuovi';

  @override
  String get openOutputFolder => 'Apri cartella di output';

  @override
  String get patcherTitle => 'Patcher ROM';

  @override
  String get patcherRomFile => 'File ROM';

  @override
  String get patcherPatchFile => 'File patch';

  @override
  String get patcherOutputFile => 'File di output';

  @override
  String get patcherSameFolder => 'Stessa cartella della ROM';

  @override
  String get patcherIgnoreChecksum => 'Ignora errori di checksum';

  @override
  String get patcherApplyButton => 'Applica patch';

  @override
  String get patcherSuccess => 'Patch applicata con successo!';

  @override
  String get patcherFormat => 'Formato';

  @override
  String get patcherChecksumPassed => 'superato';

  @override
  String get patcherChecksumSkipped => 'saltato';

  @override
  String get patcherQueueTab => 'Coda patch';

  @override
  String get patcherQueueAddPatch => 'Aggiungi patch';

  @override
  String get patcherQueueEmpty => 'Aggiungi patch per applicarle in ordine.';

  @override
  String get patcherQueueApplyButton => 'Applica coda';

  @override
  String patcherQueueSuccess(int count) {
    return '$count patch applicate';
  }

  @override
  String get patcherQueueRemove => 'Rimuovi';

  @override
  String get patcherQueueMoveUp => 'Sposta su';

  @override
  String get patcherQueueMoveDown => 'Sposta giù';

  @override
  String get patcherQueueOverwrite => 'Sovrascrivi la ROM di origine';

  @override
  String get patcherDropHint => 'Trascina qui i file ROM e patch';

  @override
  String get toolsTitle => 'Strumenti';

  @override
  String get compressorTitle => 'Compressore ROM';

  @override
  String get compressorAddFiles => 'Aggiungi file';

  @override
  String get compressorAddFolder => 'Aggiungi cartella';

  @override
  String get compressorOutputFormat => 'Formato di output';

  @override
  String get compressorLevel => 'Livello di compressione';

  @override
  String get compressorLevelFast => 'Veloce';

  @override
  String get compressorLevelNormal => 'Normale';

  @override
  String get compressorLevelUltra => 'Ultra';

  @override
  String get compressorDeleteSource => 'Elimina l\'origine al termine';

  @override
  String get compressorSameFolder => 'Stessa cartella dell\'origine';

  @override
  String compressorButton(int count) {
    return 'Comprimi ($count file)';
  }

  @override
  String get compressorSkipped => 'Saltato (già compresso)';

  @override
  String get m3uTitle => 'Generatore M3U';

  @override
  String get m3uDropHint => 'Trascina qui i file del disco';

  @override
  String get m3uOutputLabel => 'Cartella di output';

  @override
  String get m3uButton => 'Genera M3U';

  @override
  String m3uSuccess(String filename) {
    return 'Creato: $filename';
  }

  @override
  String get cueGeneratorTitle => 'Generatore CUE';

  @override
  String get cueGeneratorBinFile => 'File BIN';

  @override
  String get cueGeneratorDetectedMode => 'Modalità rilevata';

  @override
  String get cueGeneratorButton => 'Genera CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Creato: $filename';
  }

  @override
  String get binMergerTitle => 'Unione BIN';

  @override
  String get binMergerCueFile => 'File CUE (multitraccia)';

  @override
  String binMergerDetected(int count) {
    return 'Rilevati: $count file BIN';
  }

  @override
  String get binMergerButton => 'Unisci BIN';

  @override
  String binMergerSuccess(String filename) {
    return 'Unito: $filename';
  }

  @override
  String get headerRemoverTitle => 'Rimozione intestazione';

  @override
  String get headerRemoverSystem => 'Sistema';

  @override
  String get headerRemoverFound => 'Intestazione trovata';

  @override
  String get headerRemoverNotFound => 'Nessuna intestazione trovata';

  @override
  String get headerRemoverConfidence => 'Affidabilità';

  @override
  String get headerRemoverBackup => 'Conserva backup (.bak)';

  @override
  String get headerRemoverButton => 'Rimuovi intestazione';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM pulita: $filename';
  }

  @override
  String get headerRemoverNoHeader =>
      'Nessuna intestazione di copier rilevata.';

  @override
  String get onlineFeaturesSection => 'Funzioni online';

  @override
  String get onlineFeaturesSub =>
      'Tutte le funzioni sono facoltative. Nessun dato viene raccolto senza il tuo consenso.';

  @override
  String get autoUpdateTitle => 'Controlla automaticamente gli aggiornamenti';

  @override
  String get autoUpdateSub =>
      'Controlla su GitHub all\'avvio se esiste una versione più recente';

  @override
  String get autoUpdateCheckNow => 'Controlla ora';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Sei aggiornato ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Aggiornamento disponibile: v$version';
  }

  @override
  String get autoUpdateDownload => 'Scarica';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle => 'Attiva il controllo hash di RetroAchievements';

  @override
  String get raEnabledSub =>
      'Verifica se la ROM è supportata prima del caricamento';

  @override
  String get raUsername => 'Nome utente';

  @override
  String get raApiKey => 'Chiave API';

  @override
  String get raApiKeyHint =>
      'Ottieni la chiave su retroachievements.org/settings';

  @override
  String get raHashChecking => 'Controllo hash...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Supportato — $title ($count obiettivi)';
  }

  @override
  String get raHashNotFound => '⚠️ Non trovato su RetroAchievements';

  @override
  String get raSaveCredentials => 'Salva';

  @override
  String get navPatch => 'Patch';

  @override
  String get navTools => 'Strumenti';

  @override
  String get navPlugins => 'Plugin';

  @override
  String get mediaTypeTitle => 'Tipo di supporto non riconosciuto';

  @override
  String mediaTypeBody(String file) {
    return 'Tipo di supporto non riconosciuto: questo gioco è un CD o un DVD?\n\nFile: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'Annulla';

  @override
  String get commonOk => 'OK';

  @override
  String get commonAdd => 'Aggiungi';

  @override
  String get commonDone => 'Fatto';

  @override
  String get commonApply => 'Applica';

  @override
  String get commonRemove => 'Rimuovi';

  @override
  String get commonInstall => 'Installa';

  @override
  String get pluginsTabInstalled => 'Plugin installati 📦';

  @override
  String get pluginsTabStore => 'Negozio di plugin 🌐🛒';

  @override
  String get pluginsTabStudio => 'Crea / Studio 🛠️';

  @override
  String get pluginsDropTitle => 'Trascina qui l\'archivio .orplug';

  @override
  String get pluginsDropSubtitle =>
      'Installa strumenti ROM, estensioni e formati personalizzati';

  @override
  String get pluginsBrowse => 'Sfoglia file .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Plugin installati ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Nessun plugin installato';

  @override
  String get pluginsEmptyBody =>
      'Trascina un pacchetto .orplug qui sopra o esplora i plugin della community nel negozio.';

  @override
  String get pluginsUninstall => 'Disinstalla';

  @override
  String get pluginsUninstallTitle => 'Disinstalla plugin';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'Vuoi davvero disinstallare \"$name\" ($id)?';
  }

  @override
  String get pluginsInstallFailed => 'Installazione non riuscita';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name è già installato';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name installato';
  }

  @override
  String get storeTitle => 'Marketplace dei plugin';

  @override
  String get storeRefresh => 'Aggiorna catalogo';

  @override
  String get storeSubtitleLive =>
      'Plugin ufficiali e della community, serviti in tempo reale dal negozio.';

  @override
  String get storeSubtitleCached =>
      'Ultimo catalogo memorizzato nella cache. Riconnettiti per aggiornare.';

  @override
  String get storeBadgeLive => 'In linea';

  @override
  String get storeBadgeOffline => 'Offline';

  @override
  String get storeSearchHint => 'Cerca plugin, editori, route…';

  @override
  String get storeAll => 'Tutti';

  @override
  String get storeOfflineTitle => 'ROMéo è offline';

  @override
  String get storeEmptyTitle => 'Nessun plugin pubblicato';

  @override
  String get storeNoMatchTitle => 'Nessun plugin corrisponde ai filtri';

  @override
  String get storeOfflineBody =>
      'Impossibile raggiungere il negozio e nessuna copia è in cache. Controlla la connessione e aggiorna.';

  @override
  String get storeEmptyBody => 'Torna presto: nuovi plugin arrivano spesso.';

  @override
  String get storeNoMatchBody =>
      'Prova un altro termine di ricerca o una categoria.';

  @override
  String get storeVerifiedPublisher => 'Editore verificato';

  @override
  String get storeInstalled => 'Installato';

  @override
  String storeByPublisher(String name) {
    return 'di $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'core ≥ $version';
  }

  @override
  String get deepLinkTitle => 'Installare il plugin dal link?';

  @override
  String get deepLinkBody =>
      'Un link openrom:// vuole installare un plugin. Controllalo prima di continuare.';

  @override
  String get deepLinkPlugin => 'Plugin';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Versione';

  @override
  String get deepLinkPublisher => 'Editore';

  @override
  String get deepLinkCategory => 'Categoria';

  @override
  String get deepLinkRequiresCore => 'Richiede core';

  @override
  String get deepLinkVerified =>
      'Il download viene verificato con lo SHA-256 pubblicato prima dell\'installazione.';

  @override
  String get deepLinkNotFoundTitle => 'Plugin non trovato';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Nessun plugin con l\'ID \"$id\" trovato nel catalogo del negozio.';
  }

  @override
  String get studioTitle => 'Studio visuale per .orplug';

  @override
  String get studioIntro =>
      'Crea un nuovo plugin o apri una cartella di progetto esistente.';

  @override
  String get studioNew => 'Nuovo';

  @override
  String get studioOpen => 'Apri';

  @override
  String get studioRescan => 'Riscansiona progetto';

  @override
  String get studioIdentity => 'Identità';

  @override
  String get studioPluginId => 'ID plugin';

  @override
  String get studioDisplayName => 'Nome visualizzato';

  @override
  String get studioVersion => 'Versione (SemVer)';

  @override
  String get studioMinCore => 'Versione minima del core';

  @override
  String get studioCategory => 'Categoria';

  @override
  String get studioPublisher => 'Editore';

  @override
  String get studioPublisherId => 'ID editore';

  @override
  String get studioPublisherName => 'Nome editore';

  @override
  String get studioVerified => 'Verificato';

  @override
  String get studioVerifiedTip =>
      'Gli editori verificati ottengono la spunta blu nel negozio';

  @override
  String get studioDescriptionRoutes => 'Descrizione e route';

  @override
  String get studioDescription => 'Descrizione';

  @override
  String get studioRouteHint => 'Aggiungi route (es. ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Nessuna route.';

  @override
  String get studioBinaries => 'Binari';

  @override
  String get studioBinariesHelp =>
      'Allega un eseguibile per piattaforma. Gli hash SHA-256 vengono calcolati automaticamente al salvataggio o alla build.';

  @override
  String get studioNotSet => 'non impostato';

  @override
  String get studioReplace => 'Sostituisci';

  @override
  String get studioExecutionArgs => 'Argomenti di esecuzione';

  @override
  String get studioPlaceholders =>
      'Segnaposto: bin (eseguibile) · in (input) · out (output) · outdir (cartella di output) · cue (foglio CUE)';

  @override
  String get studioArgsTemplate => 'Modello di argomenti';

  @override
  String get studioBuild => 'Compila';

  @override
  String get studioSaveManifest => 'Salva manifest';

  @override
  String get studioValidate => 'Valida';

  @override
  String get studioBuildPackage => 'Compila .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Ultima build: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Copia JSON del marketplace';

  @override
  String get studioMarketplaceCopied => 'JSON del marketplace copiato';

  @override
  String get studioManifestValid => 'Il manifest è valido';

  @override
  String get studioValidationIssues => 'Problemi di validazione';

  @override
  String get studioBuiltTitle => '.orplug compilato';

  @override
  String get studioArchive => 'Archivio';

  @override
  String get studioSize => 'Dimensione';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes byte';
  }

  @override
  String get studioMarketplaceEntry =>
      'Voce del marketplace (incollala nel catalogo del negozio):';

  @override
  String get studioCopyJson => 'Copia JSON';

  @override
  String get studioNewProjectTitle => 'Scegli dove creare il plugin';

  @override
  String get studioOpenProjectTitle =>
      'Scegli una cartella di progetto del plugin';

  @override
  String get studioDefaultName => 'Il mio strumento';

  @override
  String get themeEditorTitle => 'Editor dei temi';

  @override
  String get themeThemeName => 'Nome del tema';

  @override
  String get themePickWallpaper => 'Scegli uno sfondo (GIF, PNG, JPG o WebP)';

  @override
  String get themePickDropzone =>
      'Scegli un\'illustrazione per l\'area di rilascio (GIF o PNG)';

  @override
  String get themePickFont => 'Scegli un font per l\'interfaccia (TTF o OTF)';

  @override
  String get themeImportSkinBundle => 'Importa pacchetto .orskin';

  @override
  String get themeExportSkinBundle => 'Esporta pacchetto .orskin';

  @override
  String get themeImportShort => 'Importa .orskin';

  @override
  String get themeExportShort => 'Esporta .orskin';

  @override
  String themeImportFailed(String error) {
    return 'Importazione non riuscita: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Esportazione non riuscita: $error';
  }

  @override
  String themeImported(String name) {
    return 'Tema \"$name\" importato';
  }

  @override
  String themeExported(String path) {
    return 'Esportato in $path';
  }

  @override
  String get themePickColor => 'Scegli colore';

  @override
  String get themeHue => 'Tonalità';

  @override
  String get themeSaturation => 'Saturazione';

  @override
  String get themeValue => 'Luminosità';

  @override
  String get themeColors => 'Colori';

  @override
  String get themeBackground => 'Sfondo';

  @override
  String get themeSurface => 'Superficie';

  @override
  String get themeAccent => 'Accento';

  @override
  String get themeTextPrimary => 'Testo primario';

  @override
  String get themeTextSecondary => 'Testo secondario';

  @override
  String get themeSidebarBg => 'Sfondo barra laterale';

  @override
  String get themeCardBg => 'Sfondo schede';

  @override
  String get themeTerminalBg => 'Sfondo terminale';

  @override
  String get themeTerminalText => 'Testo terminale';

  @override
  String get themeGeometry => 'Geometria del tema e sfondo';

  @override
  String get themeCornerRadius => 'Raggio degli angoli';

  @override
  String get themeWallpaperOpacity => 'Opacità sfondo';

  @override
  String get themeWallpaperBlur => 'Sfocatura sfondo';

  @override
  String get themeChooseWallpaper => 'Scegli sfondo';

  @override
  String get themeChooseDropzone => 'Scegli area di rilascio';

  @override
  String get themeChooseFont => 'Scegli font';

  @override
  String get themeSidebarTabs => 'Schede della barra laterale';

  @override
  String get themeSidebarTabsHelp =>
      'Deseleziona una scheda per nasconderla dalla barra laterale e dalla navigazione.';

  @override
  String get themeSaveTheme => 'Salva tema';

  @override
  String get themeLivePreview => 'Anteprima live';

  @override
  String get settingsLanguage => 'Lingua';

  @override
  String get settingsAudioCodec => 'Codec audio CD (CHD)';

  @override
  String get settingsCodecFlac => 'Senza perdita (FLAC) - consigliato';

  @override
  String get settingsCodecVorbis => 'Compressione massima (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Esegue chdman verify sui file CHD appena creati';

  @override
  String get settingsSameFolder => 'Stessa cartella del file di origine';

  @override
  String get settingsSelectDir => 'Seleziona cartella...';

  @override
  String get settingsThemeSystem => 'Sistema';

  @override
  String get settingsThemeLight => 'Chiaro';

  @override
  String get settingsThemeDark => 'Scuro';

  @override
  String get settingsUpdateError =>
      'Errore durante il controllo degli aggiornamenti';

  @override
  String get settingsRaSaved => 'Credenziali RetroAchievements salvate';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Attiva la ricerca hash Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifica i giochi inviando lo SHA-1 della ROM a hasheous.org. Disattivato per impostazione predefinita; viene inviato solo l\'hash del file.';

  @override
  String get batchTitle => 'Lotto completato! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Hai risparmiato $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'giochi',
      one: 'gioco',
    );
    return '(riduzione del $percent) su $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'file',
      one: 'file',
    );
    return '$count $_temp0 elaborati con successo!';
  }

  @override
  String get batchAwesome => 'Fantastico!';

  @override
  String get hasheousUnknown => 'Titolo sconosciuto';

  @override
  String hasheousMore(int count) {
    return '+ altri $count';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'Verificato in $source';
  }

  @override
  String get hasheousNoMatch =>
      'Nessuna corrispondenza nei database di preservazione.';

  @override
  String get toolsTabCue => 'Editor CUE';

  @override
  String get toolsTabRenamer => 'Rinomina ROM';

  @override
  String get toolsTab1g1r => 'Pulizia 1G1R';

  @override
  String get toolsTabHasher => 'Strumento hash ROM';

  @override
  String get toolsWatchTitle => 'Cartella monitorata';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcola CRC32, MD5, SHA-1 e SHA-256 in un\'unica passata continua.';

  @override
  String get toolsHasherDrop => 'Trascina una ROM qui o fai clic per sfogliare';

  @override
  String get toolsChooseFile => 'Scegli file';

  @override
  String get toolsComputeHashes => 'Calcola hash';

  @override
  String get toolsResults => 'Risultati';

  @override
  String get toolsCopyAll => 'Copia tutto';

  @override
  String get toolsFileSize => 'Dimensione file';

  @override
  String get toolsIdentifying => 'Identificazione…';

  @override
  String get toolsIdentifyGame => 'Identifica gioco (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Invia lo SHA-1 del file a hasheous.org. Attivalo in Impostazioni → Funzioni online.';

  @override
  String get toolsWatchStopped => 'Monitoraggio interrotto.';

  @override
  String get toolsWatchNeedFolders =>
      'Seleziona prima una cartella di input e una di output.';

  @override
  String get toolsChooseFolder => 'Scegli cartella…';

  @override
  String get toolsWatchIntro =>
      'Converti automaticamente le ROM quando arrivano in una cartella.';

  @override
  String get toolsInputFolder => 'Cartella di input';

  @override
  String get toolsOutputFolder => 'Cartella di output';

  @override
  String get toolsTargetFormat => 'Formato di destinazione';

  @override
  String get toolsDeleteSource => 'Elimina l\'origine dopo la conversione';

  @override
  String get toolsStopWatching => 'Interrompi monitoraggio';

  @override
  String get toolsStartWatching => 'Avvia monitoraggio';

  @override
  String get toolsActive => 'Attivo';

  @override
  String get toolsLiveLog => 'Log live';

  @override
  String get toolsNoActivity => 'Nessuna attività.';

  @override
  String themeSaved(String name) {
    return 'Tema \"$name\" salvato!';
  }

  @override
  String get toolsClearCompleted => 'Cancella completati';

  @override
  String get toolsOpenCue => 'Apri .cue';

  @override
  String get toolsSave => 'Salva';

  @override
  String get toolsSelectMameDat => 'Seleziona file MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'Nessun DAT selezionato';

  @override
  String get toolsSelectArcadeRomsFolder => 'Seleziona cartella ROM arcade';

  @override
  String get toolsNoFolderSelected => 'Nessuna cartella selezionata';

  @override
  String get toolsAuditArcadeCollection => 'Controlla raccolta arcade';

  @override
  String get toolsArcadeIntro =>
      'Confronta i set ROM arcade con un MAME XML / Logiqx DAT: verifica i CRC dei chip, le dipendenze BIOS/parent e le immagini CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Gestore arcade / MAME';

  @override
  String get toolsAuditingCollection => 'Controllo raccolta…';

  @override
  String toolsAuditFailed(String error) {
    return 'Controllo non riuscito: $error';
  }

  @override
  String get toolsSelectFolder => 'Seleziona cartella';

  @override
  String get toolsImportDat => 'Importa DAT';

  @override
  String get toolsRomCollectionFolder => 'Cartella raccolta ROM';

  @override
  String get toolsDatLibrary => 'Libreria DAT';

  @override
  String get toolsRomFolder => 'Cartella ROM';

  @override
  String get toolsScan => 'Scansiona';

  @override
  String get toolsDryRun => 'Simulazione';

  @override
  String get toolsDryRunPreview => 'Simulazione / Anteprima';

  @override
  String get toolsNoDatsImported =>
      'Nessun DAT importato. Importa un file DAT No-Intro o Redump.';

  @override
  String get toolsRegionPriorityOrder => 'Ordine di priorità delle regioni';

  @override
  String get toolsDatImported => 'DAT importato con successo';

  @override
  String toolsImportFailed(String error) {
    return 'Importazione non riuscita: $error';
  }

  @override
  String get toolsScanning => 'Scansione...';

  @override
  String toolsScanFailed(String error) {
    return 'Scansione non riuscita: $error';
  }

  @override
  String get toolsSimulating => 'Simulazione...';

  @override
  String get toolsRenaming => 'Rinomina in corso...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count file verrebbero rinominati (simulazione)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count file rinominati con successo';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Rinomina non riuscita: $error';
  }

  @override
  String get toolsPreviewRename => 'Anteprima rinomina';

  @override
  String get toolsRename => 'Rinomina';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Risultati: $matched abbinati · $unmatched non abbinati';
  }

  @override
  String get toolsMissingChdDisks => 'Dischi CHD mancanti';

  @override
  String get toolsRequiredChdImage => 'immagine CHD richiesta';

  @override
  String get settingsPerformance => 'Prestazioni';

  @override
  String get settingsSimdMode => 'Modalità SIMD (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'Accelera creazione ed estrazione CHD con una build di chdman ottimizzata SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'Informazioni sulla modalità SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'La modalità SIMD usa una build chdman-simd separata su x86_64. Aggiunge una pipeline a triplo buffer che decomprime i blocchi CHD successivi mentre calcola l\'hash di quello corrente, hashing AVX2 e SHA-NI distribuito a runtime, inflate zlib-ng e ottimizzazione FLAC/LZMA. La creazione e l\'estrazione CHD sono in genere fino a ~3x più veloci, mentre l\'output .chd resta identico byte per byte. Le CPU senza AVX2 o SHA-NI usano automaticamente percorsi SSE2 ottimizzati. Su ARM64, o se chdman-simd non è installato, OpenROM torna automaticamente al chdman standard.';

  @override
  String get pluginRunAction => 'Esegui';

  @override
  String get pluginRunning => 'Esecuzione...';

  @override
  String pluginRunSuccess(String name) {
    return '$name completato con successo';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Azione del plugin non riuscita: $error';
  }

  @override
  String get pluginTrustVerified => 'Editore verificato';

  @override
  String get pluginTrustScript =>
      'Plugin di script: esegue codice su questo dispositivo';

  @override
  String get pluginTrustUnverified => 'Editore non verificato';

  @override
  String get pluginUiTitle => 'Plugin';

  @override
  String get pluginUiDescription => 'Compila i campi ed esegui un\'azione.';

  @override
  String get pluginUiSelectFile => 'Scegli file';

  @override
  String get pluginUiSelectFiles => 'Scegli file';

  @override
  String get pluginUiSaveFile => 'Scegli file di output';

  @override
  String get pluginUiSelectFolder => 'Scegli cartella';

  @override
  String get pluginUiOutputDir => 'Cartella di output';

  @override
  String get pluginUiChooseOption => 'Scegli un\'opzione';

  @override
  String get pluginUiRequired => 'Obbligatorio';

  @override
  String get pluginUiRun => 'Esegui azione';

  @override
  String get pluginUiNoUi => 'Questo plugin non fornisce un\'interfaccia.';

  @override
  String get pluginUiRequiredFields => 'Compila prima i campi obbligatori.';

  @override
  String get pluginUiLog => 'Output';

  @override
  String pluginUiExitCode(int code) {
    return 'Codice di uscita: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Questo plugin esegue uno script fuori dalla sandbox di OpenROM. Esegui solo plugin affidabili.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Elemento UI non supportato: $type';
  }

  @override
  String get patcherOutputNaming => 'Nome di output';

  @override
  String get patcherNamingSuffix => 'Suffisso (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Nome file patch';

  @override
  String get patcherArchiveRom => 'Archivia: la ROM viene modificata sul posto';

  @override
  String get patcherBatchBuild => 'Build a lotti';

  @override
  String get patcherBatchHint => 'Crea una patch per ogni ROM modificata';

  @override
  String get patcherBatchModified => 'ROM modificate';

  @override
  String get patcherBatchAddFiles => 'Aggiungi file';

  @override
  String get patcherBatchEmpty => 'Nessuna ROM modificata aggiunta.';

  @override
  String get patcherBatchOutputDir => 'Cartella di output';

  @override
  String get patcherBatchRun => 'Compila patch';

  @override
  String get patcherBatchResults => 'Risultati del lotto';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Compilate: $built • Non riuscite: $failed';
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
  String get presetTitle => 'Preset emulatore';

  @override
  String get presetNone => 'Nessuno';

  @override
  String get presetNoneDesc => 'Usa il formato selezionato nelle impostazioni.';

  @override
  String get presetAuto => 'Automatico (il migliore per console)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'Immagini disco PS2 -> CHD in modalità DVD. Un file per gioco, veloce da sfogliare in PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'Immagini disco PS1 -> CHD in modalità CD. I giochi multi-disco ricevono una playlist M3U.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'ISO PSP -> CSO con blocchi da 2048 byte per PPSSPP e PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'Immagini GameCube e Wii -> RVZ (zstd:5). Più piccole dell\'ISO e dal caricamento rapido.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Formato migliore per console, copiato nelle cartelle EmuDeck/ES-DE.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Formato migliore per console, copiato nelle cartelle RetroDECK.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Formato migliore per console, copiato nelle cartelle Batocera.';

  @override
  String get deleteSourceAfterConversion =>
      'Elimina l\'origine dopo la conversione';

  @override
  String get settingsDeleteSourceSub =>
      'Solo dopo un controllo di integrità riuscito.';

  @override
  String get settingsDeleteSourceWarning =>
      'Attenzione: i file di origine vengono eliminati definitivamente. Conserva dei backup.';

  @override
  String get syncTitle => 'Sincronizzazione console portatile';

  @override
  String get syncIntro =>
      'Converti e copia solo i giochi mancanti su una scheda SD o console portatile. I file di destinazione esistenti vengono saltati.';

  @override
  String get syncSourceFolder => 'Cartella di origine';

  @override
  String get syncTargetFolder => 'Cartella di destinazione (scheda SD)';

  @override
  String get syncFrontend => 'Struttura delle cartelle';

  @override
  String get syncPreset => 'Preset';

  @override
  String get syncFrontendNone => 'Piatta (senza cartelle per console)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Preferisci edizioni RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'In caso di titoli duplicati, conserva l\'edizione riconosciuta da RA.';

  @override
  String get syncVerifyAfter => 'Verifica dopo la conversione';

  @override
  String get syncVerifyAfterSub =>
      'Controlla l\'output CHD/nintool e i dati CSO prima di terminare.';

  @override
  String get syncDeleteSource => 'Elimina l\'origine dopo la sincronizzazione';

  @override
  String get syncDeleteSourceSub =>
      'Solo dopo un controllo di integrità riuscito.';

  @override
  String get syncDeleteSourceWarning =>
      'Attenzione: i file di origine vengono eliminati definitivamente. Conserva dei backup.';

  @override
  String get syncEstimate => 'Stima';

  @override
  String get syncStart => 'Avvia sincronizzazione';

  @override
  String get syncChooseFolders =>
      'Scegli una cartella di origine e una di destinazione.';

  @override
  String get syncPlanTitle => 'Piano di sincronizzazione';

  @override
  String syncPlanScanned(String count) {
    return 'File analizzati: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Necessario: $required - Libero: $free';
  }

  @override
  String get syncNotEnoughSpace =>
      'Spazio libero insufficiente sulla destinazione.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Convertiti: $converted - Copiati: $copied - Saltati: $skipped - Non riusciti: $failed';
  }

  @override
  String get syncLastPlan => 'Ultima stima';

  @override
  String get syncDeleteConfirmTitle => 'Eliminare i file di origine?';

  @override
  String get syncDeleteConfirmBody =>
      'I file di origine vengono eliminati solo dopo che ogni output supera la verifica. L\'operazione è irreversibile.';

  @override
  String get syncDeleteConfirmAction => 'Elimina origini';

  @override
  String get cancel => 'Annulla';

  @override
  String get close => 'Chiudi';
}
