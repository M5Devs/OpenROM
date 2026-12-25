// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Spanish Castilian (`es`).
class AppLocalizationsEs extends AppLocalizations {
  AppLocalizationsEs([String locale = 'es']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Suite universal de conversión de ROM';

  @override
  String get convertButton => 'Convertir';

  @override
  String convertButtonWithCount(int count) {
    return 'Convertir ($count archivos)';
  }

  @override
  String get dropZoneHint => 'Arrastra y suelta archivos ROM aquí';

  @override
  String get dropZoneSubHint => 'o haz clic para explorar';

  @override
  String get settingsTitle => 'Ajustes de conversión';

  @override
  String get outputFormat => 'Formato de salida';

  @override
  String get compressionLevel => 'Nivel de compresión';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Alto';

  @override
  String get compressionMax => 'Máximo';

  @override
  String get postProcessing => 'Posprocesado';

  @override
  String get verifyAfterConversion => 'Verificar después de convertir';

  @override
  String get outputDestination => 'Destino de salida';

  @override
  String get browse => 'Examinar';

  @override
  String get statusWaiting => 'Esperando...';

  @override
  String get statusConverting => 'Convirtiendo...';

  @override
  String get statusDone => 'Hecho';

  @override
  String get statusFailed => 'Error';

  @override
  String get settingsScreen => 'Ajustes';

  @override
  String get aboutScreen => 'Acerca de';

  @override
  String get themeScreen => 'Temas';

  @override
  String get errorCoreNotFound =>
      'Falta openrom-core en la carpeta de la aplicación.';

  @override
  String get errorUnsupportedFormat =>
      'Este formato no se puede convertir al formato de salida seleccionado.';

  @override
  String get errorDiskSpace =>
      'No hay suficiente espacio libre para completar esta conversión.';

  @override
  String get errorToolFailed =>
      'La herramienta de conversión (chdman/maxcso) terminó de forma inesperada.';

  @override
  String get errorConversionFailed =>
      'La conversión se detuvo antes de completarse.';

  @override
  String get errorFileNotFound =>
      'El archivo de entrada se movió o se eliminó.';

  @override
  String get errorOutputDirNotFound =>
      'La carpeta de salida seleccionada ya no existe.';

  @override
  String get errorPermissionDenied =>
      'OpenROM no puede escribir en la carpeta de salida.';

  @override
  String get errorCorruptedFile =>
      'El archivo parece estar dañado o tiene 0 bytes.';

  @override
  String get errorUnknown => 'Algo salió mal. Puede ser un error del programa.';

  @override
  String get errorDetailsLabel => 'Detalles';

  @override
  String get errorSandboxPermissionTitle => 'Se necesita permiso de Flatpak';

  @override
  String get errorSandboxPermission =>
      'OpenROM no puede leer esta ruta dentro del entorno aislado de Flatpak. Concede acceso a esta carpeta en Flatseal e inténtalo de nuevo.';

  @override
  String get errorSandboxPermissionActionLabel => 'Abrir Flatseal';

  @override
  String get retryButton => 'Reintentar';

  @override
  String get closeButton => 'Cerrar';

  @override
  String get reportBugButton => 'Informar de un error';

  @override
  String get clearQueue => 'Vaciar cola';

  @override
  String get removeFile => 'Quitar';

  @override
  String get openOutputFolder => 'Abrir carpeta de salida';

  @override
  String get patcherTitle => 'Parcheador de ROM';

  @override
  String get patcherRomFile => 'Archivo ROM';

  @override
  String get patcherPatchFile => 'Archivo de parche';

  @override
  String get patcherOutputFile => 'Archivo de salida';

  @override
  String get patcherSameFolder => 'Misma carpeta que la ROM';

  @override
  String get patcherIgnoreChecksum => 'Ignorar errores de suma de comprobación';

  @override
  String get patcherApplyButton => 'Aplicar parche';

  @override
  String get patcherSuccess => '¡Parcheado correctamente!';

  @override
  String get patcherFormat => 'Formato';

  @override
  String get patcherChecksumPassed => 'correcto';

  @override
  String get patcherChecksumSkipped => 'omitido';

  @override
  String get patcherQueueTab => 'Cola de parches';

  @override
  String get patcherQueueAddPatch => 'Añadir parche';

  @override
  String get patcherQueueEmpty => 'Añade parches para aplicarlos en orden.';

  @override
  String get patcherQueueApplyButton => 'Aplicar cola';

  @override
  String patcherQueueSuccess(int count) {
    return '$count parches aplicados';
  }

  @override
  String get patcherQueueRemove => 'Quitar';

  @override
  String get patcherQueueMoveUp => 'Subir';

  @override
  String get patcherQueueMoveDown => 'Bajar';

  @override
  String get patcherQueueOverwrite => 'Sobrescribir la ROM de origen';

  @override
  String get patcherDropHint => 'Arrastra aquí los archivos ROM y de parche';

  @override
  String get toolsTitle => 'Herramientas';

  @override
  String get compressorTitle => 'Compresor de ROM';

  @override
  String get compressorAddFiles => 'Añadir archivos';

  @override
  String get compressorAddFolder => 'Añadir carpeta';

  @override
  String get compressorOutputFormat => 'Formato de salida';

  @override
  String get compressorLevel => 'Nivel de compresión';

  @override
  String get compressorLevelFast => 'Rápido';

  @override
  String get compressorLevelNormal => 'Normal';

  @override
  String get compressorLevelUltra => 'Ultra';

  @override
  String get compressorDeleteSource => 'Eliminar el origen al terminar';

  @override
  String get compressorSameFolder => 'Misma carpeta que el origen';

  @override
  String compressorButton(int count) {
    return 'Comprimir ($count archivos)';
  }

  @override
  String get compressorSkipped => 'Omitido (ya comprimido)';

  @override
  String get m3uTitle => 'Generador de M3U';

  @override
  String get m3uDropHint => 'Arrastra aquí los archivos de disco';

  @override
  String get m3uOutputLabel => 'Carpeta de salida';

  @override
  String get m3uButton => 'Generar M3U';

  @override
  String m3uSuccess(String filename) {
    return 'Creado: $filename';
  }

  @override
  String get cueGeneratorTitle => 'Generador de CUE';

  @override
  String get cueGeneratorBinFile => 'Archivo BIN';

  @override
  String get cueGeneratorDetectedMode => 'Modo detectado';

  @override
  String get cueGeneratorButton => 'Generar CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Creado: $filename';
  }

  @override
  String get binMergerTitle => 'Fusión de BIN';

  @override
  String get binMergerCueFile => 'Archivo CUE (multipista)';

  @override
  String binMergerDetected(int count) {
    return 'Detectados: $count archivos BIN';
  }

  @override
  String get binMergerButton => 'Fusionar BIN';

  @override
  String binMergerSuccess(String filename) {
    return 'Fusionado: $filename';
  }

  @override
  String get headerRemoverTitle => 'Eliminador de cabecera';

  @override
  String get headerRemoverSystem => 'Sistema';

  @override
  String get headerRemoverFound => 'Cabecera encontrada';

  @override
  String get headerRemoverNotFound => 'No se encontró cabecera';

  @override
  String get headerRemoverConfidence => 'Confianza';

  @override
  String get headerRemoverBackup => 'Guardar copia de seguridad (.bak)';

  @override
  String get headerRemoverButton => 'Eliminar cabecera';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM limpia: $filename';
  }

  @override
  String get headerRemoverNoHeader =>
      'No se detectó ninguna cabecera de copiador.';

  @override
  String get onlineFeaturesSection => 'Funciones en línea';

  @override
  String get onlineFeaturesSub =>
      'Todas las funciones son opcionales. No se recopilan datos sin tu consentimiento.';

  @override
  String get autoUpdateTitle => 'Buscar actualizaciones automáticamente';

  @override
  String get autoUpdateSub =>
      'Comprueba en GitHub al iniciar si hay una versión más reciente';

  @override
  String get autoUpdateCheckNow => 'Comprobar ahora';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Tienes la última versión ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Actualización disponible: v$version';
  }

  @override
  String get autoUpdateDownload => 'Descargar';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle =>
      'Activar la comprobación de hash de RetroAchievements';

  @override
  String get raEnabledSub =>
      'Comprueba si tu ROM es compatible antes de cargarla';

  @override
  String get raUsername => 'Nombre de usuario';

  @override
  String get raApiKey => 'Clave de API';

  @override
  String get raApiKeyHint =>
      'Consigue tu clave en retroachievements.org/settings';

  @override
  String get raHashChecking => 'Comprobando hash...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Compatible — $title ($count logros)';
  }

  @override
  String get raHashNotFound => '⚠️ No encontrado en RetroAchievements';

  @override
  String get raSaveCredentials => 'Guardar';

  @override
  String get navPatch => 'Parche';

  @override
  String get navTools => 'Herramientas';

  @override
  String get navPlugins => 'Complementos';

  @override
  String get mediaTypeTitle => 'Tipo de medio no reconocido';

  @override
  String mediaTypeBody(String file) {
    return 'Tipo de medio no reconocido: ¿este juego es un CD o un DVD?\n\nArchivo: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'Cancelar';

  @override
  String get commonOk => 'Aceptar';

  @override
  String get commonAdd => 'Añadir';

  @override
  String get commonDone => 'Hecho';

  @override
  String get commonApply => 'Aplicar';

  @override
  String get commonRemove => 'Quitar';

  @override
  String get commonInstall => 'Instalar';

  @override
  String get pluginsTabInstalled => 'Complementos instalados 📦';

  @override
  String get pluginsTabStore => 'Tienda de complementos 🌐🛒';

  @override
  String get pluginsTabStudio => 'Crear / Estudio 🛠️';

  @override
  String get pluginsDropTitle => 'Arrastra aquí el archivo .orplug';

  @override
  String get pluginsDropSubtitle =>
      'Instala herramientas de ROM, extensiones y formatos personalizados';

  @override
  String get pluginsBrowse => 'Buscar archivo .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Complementos instalados ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Aún no hay complementos instalados';

  @override
  String get pluginsEmptyBody =>
      'Suelta un paquete .orplug arriba o explora los complementos de la comunidad en la tienda.';

  @override
  String get pluginsUninstall => 'Desinstalar';

  @override
  String get pluginsUninstallTitle => 'Desinstalar complemento';

  @override
  String pluginsUninstallBody(String name, String id) {
    return '¿Seguro que quieres desinstalar \"$name\" ($id)?';
  }

  @override
  String get pluginsInstallFailed => 'Error de instalación';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name ya está instalado';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name instalado';
  }

  @override
  String get storeTitle => 'Mercado de complementos';

  @override
  String get storeRefresh => 'Actualizar catálogo';

  @override
  String get storeSubtitleLive =>
      'Complementos oficiales y de la comunidad, servidos en directo desde la tienda.';

  @override
  String get storeSubtitleCached =>
      'Mostrando el último catálogo en caché. Reconéctate para actualizar.';

  @override
  String get storeBadgeLive => 'En directo';

  @override
  String get storeBadgeOffline => 'Sin conexión';

  @override
  String get storeSearchHint => 'Buscar complementos, editores, rutas…';

  @override
  String get storeAll => 'Todos';

  @override
  String get storeOfflineTitle => 'ROMéo está sin conexión';

  @override
  String get storeEmptyTitle => 'Aún no hay complementos publicados';

  @override
  String get storeNoMatchTitle => 'Ningún complemento coincide con los filtros';

  @override
  String get storeOfflineBody =>
      'No se pudo acceder a la tienda y no hay copia en caché. Comprueba tu conexión y actualiza.';

  @override
  String get storeEmptyBody =>
      'Vuelve pronto: se publican complementos con frecuencia.';

  @override
  String get storeNoMatchBody =>
      'Prueba con otro término de búsqueda o categoría.';

  @override
  String get storeVerifiedPublisher => 'Editor verificado';

  @override
  String get storeInstalled => 'Instalado';

  @override
  String storeByPublisher(String name) {
    return 'por $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'núcleo ≥ $version';
  }

  @override
  String get deepLinkTitle => '¿Instalar el complemento desde el enlace?';

  @override
  String get deepLinkBody =>
      'Un enlace openrom:// quiere instalar un complemento. Revísalo antes de continuar.';

  @override
  String get deepLinkPlugin => 'Complemento';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Versión';

  @override
  String get deepLinkPublisher => 'Editor';

  @override
  String get deepLinkCategory => 'Categoría';

  @override
  String get deepLinkRequiresCore => 'Requiere núcleo';

  @override
  String get deepLinkVerified =>
      'La descarga se verifica con el SHA-256 publicado antes de la instalación.';

  @override
  String get deepLinkNotFoundTitle => 'Complemento no encontrado';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'No se encontró ningún complemento con el ID \"$id\" en el catálogo de la tienda.';
  }

  @override
  String get studioTitle => 'Estudio visual del generador .orplug';

  @override
  String get studioIntro =>
      'Crea un complemento nuevo o abre una carpeta de proyecto existente.';

  @override
  String get studioNew => 'Nuevo';

  @override
  String get studioOpen => 'Abrir';

  @override
  String get studioRescan => 'Volver a explorar el proyecto';

  @override
  String get studioIdentity => 'Identidad';

  @override
  String get studioPluginId => 'ID del complemento';

  @override
  String get studioDisplayName => 'Nombre visible';

  @override
  String get studioVersion => 'Versión (SemVer)';

  @override
  String get studioMinCore => 'Versión mínima del núcleo';

  @override
  String get studioCategory => 'Categoría';

  @override
  String get studioPublisher => 'Editor';

  @override
  String get studioPublisherId => 'ID del editor';

  @override
  String get studioPublisherName => 'Nombre del editor';

  @override
  String get studioVerified => 'Verificado';

  @override
  String get studioVerifiedTip =>
      'Los editores verificados obtienen la marca azul en la tienda';

  @override
  String get studioDescriptionRoutes => 'Descripción y rutas';

  @override
  String get studioDescription => 'Descripción';

  @override
  String get studioRouteHint => 'Añadir ruta (p. ej. ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Aún no hay rutas.';

  @override
  String get studioBinaries => 'Binarios';

  @override
  String get studioBinariesHelp =>
      'Adjunta un ejecutable por plataforma. Los hashes SHA-256 se calculan automáticamente al guardar o compilar.';

  @override
  String get studioNotSet => 'sin definir';

  @override
  String get studioReplace => 'Reemplazar';

  @override
  String get studioExecutionArgs => 'Argumentos de ejecución';

  @override
  String get studioPlaceholders =>
      'Marcadores: bin (ejecutable) · in (entrada) · out (salida) · outdir (carpeta de salida) · cue (archivo CUE)';

  @override
  String get studioArgsTemplate => 'Plantilla de argumentos';

  @override
  String get studioBuild => 'Compilar';

  @override
  String get studioSaveManifest => 'Guardar manifiesto';

  @override
  String get studioValidate => 'Validar';

  @override
  String get studioBuildPackage => 'Compilar .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Última compilación: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Copiar JSON del mercado';

  @override
  String get studioMarketplaceCopied => 'JSON del mercado copiado';

  @override
  String get studioManifestValid => 'El manifiesto es válido';

  @override
  String get studioValidationIssues => 'Problemas de validación';

  @override
  String get studioBuiltTitle => '.orplug compilado';

  @override
  String get studioArchive => 'Archivo';

  @override
  String get studioSize => 'Tamaño';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes bytes';
  }

  @override
  String get studioMarketplaceEntry =>
      'Entrada del mercado (pégala en el catálogo de la tienda):';

  @override
  String get studioCopyJson => 'Copiar JSON';

  @override
  String get studioNewProjectTitle => 'Elige dónde crear el complemento';

  @override
  String get studioOpenProjectTitle =>
      'Elige una carpeta de proyecto de complemento';

  @override
  String get studioDefaultName => 'Mi herramienta';

  @override
  String get themeEditorTitle => 'Editor de temas';

  @override
  String get themeThemeName => 'Nombre del tema';

  @override
  String get themePickWallpaper => 'Elige un fondo (GIF, PNG, JPG o WebP)';

  @override
  String get themePickDropzone =>
      'Elige una ilustración para la zona de arrastre (GIF o PNG)';

  @override
  String get themePickFont => 'Elige una fuente para la interfaz (TTF u OTF)';

  @override
  String get themeImportSkinBundle => 'Importar paquete .orskin';

  @override
  String get themeExportSkinBundle => 'Exportar paquete .orskin';

  @override
  String get themeImportShort => 'Importar .orskin';

  @override
  String get themeExportShort => 'Exportar .orskin';

  @override
  String themeImportFailed(String error) {
    return 'Error de importación: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Error de exportación: $error';
  }

  @override
  String themeImported(String name) {
    return 'Tema \"$name\" importado';
  }

  @override
  String themeExported(String path) {
    return 'Exportado a $path';
  }

  @override
  String get themePickColor => 'Elegir color';

  @override
  String get themeHue => 'Tono';

  @override
  String get themeSaturation => 'Saturación';

  @override
  String get themeValue => 'Brillo';

  @override
  String get themeColors => 'Colores';

  @override
  String get themeBackground => 'Fondo';

  @override
  String get themeSurface => 'Superficie';

  @override
  String get themeAccent => 'Acento';

  @override
  String get themeTextPrimary => 'Texto principal';

  @override
  String get themeTextSecondary => 'Texto secundario';

  @override
  String get themeSidebarBg => 'Fondo de la barra lateral';

  @override
  String get themeCardBg => 'Fondo de las tarjetas';

  @override
  String get themeTerminalBg => 'Fondo del terminal';

  @override
  String get themeTerminalText => 'Texto del terminal';

  @override
  String get themeGeometry => 'Geometría del tema y fondo';

  @override
  String get themeCornerRadius => 'Radio de las esquinas';

  @override
  String get themeWallpaperOpacity => 'Opacidad del fondo';

  @override
  String get themeWallpaperBlur => 'Desenfoque del fondo';

  @override
  String get themeChooseWallpaper => 'Elegir fondo';

  @override
  String get themeChooseDropzone => 'Elegir zona de arrastre';

  @override
  String get themeChooseFont => 'Elegir fuente';

  @override
  String get themeSidebarTabs => 'Pestañas de la barra lateral';

  @override
  String get themeSidebarTabsHelp =>
      'Desmarca una pestaña para ocultarla de la barra lateral y la navegación.';

  @override
  String get themeSaveTheme => 'Guardar tema';

  @override
  String get themeLivePreview => 'Vista previa en directo';

  @override
  String get settingsLanguage => 'Idioma';

  @override
  String get settingsAudioCodec => 'Códec de audio de CD (CHD)';

  @override
  String get settingsCodecFlac => 'Sin pérdida (FLAC): recomendado';

  @override
  String get settingsCodecVorbis => 'Compresión máxima (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Ejecuta chdman verify en los archivos CHD recién creados';

  @override
  String get settingsSameFolder => 'Misma carpeta que el archivo de origen';

  @override
  String get settingsSelectDir => 'Seleccionar carpeta...';

  @override
  String get settingsThemeSystem => 'Sistema';

  @override
  String get settingsThemeLight => 'Claro';

  @override
  String get settingsThemeDark => 'Oscuro';

  @override
  String get settingsUpdateError => 'Error al buscar actualizaciones';

  @override
  String get settingsRaSaved => 'Credenciales de RetroAchievements guardadas';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable =>
      'Activar la búsqueda de hash con Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifica juegos enviando el SHA-1 de la ROM a hasheous.org. Desactivado por defecto; solo se envía el hash del archivo.';

  @override
  String get batchTitle => '¡Lote completado! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Has ahorrado $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'juegos',
      one: 'juego',
    );
    return '(reducción del $percent) en $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'archivos',
      one: 'archivo',
    );
    return '¡Se procesaron correctamente $count $_temp0!';
  }

  @override
  String get batchAwesome => '¡Genial!';

  @override
  String get hasheousUnknown => 'Título desconocido';

  @override
  String hasheousMore(int count) {
    return '+ $count más';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'Verificado en $source';
  }

  @override
  String get hasheousNoMatch =>
      'No se encontró ninguna coincidencia en las bases de datos de preservación.';

  @override
  String get toolsTabCue => 'Editor de CUE';

  @override
  String get toolsTabRenamer => 'Renombrador de ROM';

  @override
  String get toolsTab1g1r => 'Limpiador 1G1R';

  @override
  String get toolsTabHasher => 'Herramienta de hash de ROM';

  @override
  String get toolsWatchTitle => 'Carpeta vigilada';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcula CRC32, MD5, SHA-1 y SHA-256 en una sola pasada continua.';

  @override
  String get toolsHasherDrop =>
      'Arrastra una ROM aquí o haz clic para explorar';

  @override
  String get toolsChooseFile => 'Elegir archivo';

  @override
  String get toolsComputeHashes => 'Calcular hashes';

  @override
  String get toolsResults => 'Resultados';

  @override
  String get toolsCopyAll => 'Copiar todo';

  @override
  String get toolsFileSize => 'Tamaño del archivo';

  @override
  String get toolsIdentifying => 'Identificando…';

  @override
  String get toolsIdentifyGame => 'Identificar juego (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Envía el SHA-1 del archivo a hasheous.org. Actívalo en Ajustes → Funciones en línea.';

  @override
  String get toolsWatchStopped => 'Vigilancia detenida.';

  @override
  String get toolsWatchNeedFolders =>
      'Primero selecciona una carpeta de entrada y otra de salida.';

  @override
  String get toolsChooseFolder => 'Elegir carpeta…';

  @override
  String get toolsWatchIntro =>
      'Convierte ROM automáticamente a medida que llegan a una carpeta.';

  @override
  String get toolsInputFolder => 'Carpeta de entrada';

  @override
  String get toolsOutputFolder => 'Carpeta de salida';

  @override
  String get toolsTargetFormat => 'Formato de destino';

  @override
  String get toolsDeleteSource => 'Eliminar el origen después de convertir';

  @override
  String get toolsStopWatching => 'Detener vigilancia';

  @override
  String get toolsStartWatching => 'Iniciar vigilancia';

  @override
  String get toolsActive => 'Activo';

  @override
  String get toolsLiveLog => 'Registro en directo';

  @override
  String get toolsNoActivity => 'Aún no hay actividad.';

  @override
  String themeSaved(String name) {
    return '¡Tema \"$name\" guardado!';
  }

  @override
  String get toolsClearCompleted => 'Borrar completados';

  @override
  String get toolsOpenCue => 'Abrir .cue';

  @override
  String get toolsSave => 'Guardar';

  @override
  String get toolsSelectMameDat => 'Seleccionar archivo MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'Ningún DAT seleccionado';

  @override
  String get toolsSelectArcadeRomsFolder =>
      'Seleccionar carpeta de ROM de arcade';

  @override
  String get toolsNoFolderSelected => 'Ninguna carpeta seleccionada';

  @override
  String get toolsAuditArcadeCollection => 'Auditar colección de arcade';

  @override
  String get toolsArcadeIntro =>
      'Audita conjuntos de ROM de arcade con MAME XML / Logiqx DAT: comprueba los CRC de los chips, las dependencias de BIOS y padre, y las imágenes CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Gestor de arcade / MAME';

  @override
  String get toolsAuditingCollection => 'Auditando colección…';

  @override
  String toolsAuditFailed(String error) {
    return 'Error de auditoría: $error';
  }

  @override
  String get toolsSelectFolder => 'Seleccionar carpeta';

  @override
  String get toolsImportDat => 'Importar DAT';

  @override
  String get toolsRomCollectionFolder => 'Carpeta de la colección de ROM';

  @override
  String get toolsDatLibrary => 'Biblioteca de DAT';

  @override
  String get toolsRomFolder => 'Carpeta de ROM';

  @override
  String get toolsScan => 'Escanear';

  @override
  String get toolsDryRun => 'Simulación';

  @override
  String get toolsDryRunPreview => 'Simulación / Vista previa';

  @override
  String get toolsNoDatsImported =>
      'Aún no se han importado DAT. Importa un archivo DAT de No-Intro o Redump.';

  @override
  String get toolsRegionPriorityOrder => 'Orden de prioridad de regiones';

  @override
  String get toolsDatImported => 'DAT importado correctamente';

  @override
  String toolsImportFailed(String error) {
    return 'Error de importación: $error';
  }

  @override
  String get toolsScanning => 'Escaneando...';

  @override
  String toolsScanFailed(String error) {
    return 'Error de escaneo: $error';
  }

  @override
  String get toolsSimulating => 'Simulando...';

  @override
  String get toolsRenaming => 'Renombrando...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return 'Se renombrarían $count archivos (simulación)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count archivos renombrados correctamente';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Error al renombrar: $error';
  }

  @override
  String get toolsPreviewRename => 'Vista previa del renombrado';

  @override
  String get toolsRename => 'Renombrar';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Resultados: $matched coincidencias · $unmatched sin coincidencia';
  }

  @override
  String get toolsMissingChdDisks => 'Discos CHD faltantes';

  @override
  String get toolsRequiredChdImage => 'imagen CHD necesaria';

  @override
  String get settingsPerformance => 'Rendimiento';

  @override
  String get settingsSimdMode => 'Modo SIMD (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'Acelera la creación y extracción de CHD con una compilación de chdman optimizada con SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'Acerca del modo SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'El modo SIMD usa una compilación independiente de chdman-simd en x86_64. Añade una canalización de triple búfer que descomprime los bloques CHD siguientes mientras calcula el hash del actual, hashing AVX2 y SHA-NI despachado en tiempo de ejecución, inflate de zlib-ng y ajuste de FLAC/LZMA. La creación y extracción de CHD suelen ser hasta ~3x más rápidas, mientras que la salida .chd sigue siendo idéntica byte a byte. Las CPU sin AVX2 o SHA-NI usan automáticamente rutas SSE2 optimizadas. En ARM64, o si chdman-simd no está instalado, OpenROM recurre automáticamente al chdman estándar.';

  @override
  String get pluginRunAction => 'Ejecutar';

  @override
  String get pluginRunning => 'Ejecutando...';

  @override
  String pluginRunSuccess(String name) {
    return '$name completado correctamente';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Error en la acción del complemento: $error';
  }

  @override
  String get pluginTrustVerified => 'Editor verificado';

  @override
  String get pluginTrustScript =>
      'Complemento de script: ejecuta código en este dispositivo';

  @override
  String get pluginTrustUnverified => 'Editor no verificado';

  @override
  String get pluginUiTitle => 'Complemento';

  @override
  String get pluginUiDescription => 'Rellena los campos y ejecuta una acción.';

  @override
  String get pluginUiSelectFile => 'Seleccionar archivo';

  @override
  String get pluginUiSelectFiles => 'Seleccionar archivos';

  @override
  String get pluginUiSaveFile => 'Elegir archivo de salida';

  @override
  String get pluginUiSelectFolder => 'Seleccionar carpeta';

  @override
  String get pluginUiOutputDir => 'Carpeta de salida';

  @override
  String get pluginUiChooseOption => 'Elige una opción';

  @override
  String get pluginUiRequired => 'Obligatorio';

  @override
  String get pluginUiRun => 'Ejecutar acción';

  @override
  String get pluginUiNoUi => 'Este complemento no ofrece interfaz.';

  @override
  String get pluginUiRequiredFields =>
      'Rellena primero los campos obligatorios.';

  @override
  String get pluginUiLog => 'Salida';

  @override
  String pluginUiExitCode(int code) {
    return 'Código de salida: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Este complemento ejecuta un script fuera del entorno aislado de OpenROM. Ejecuta solo complementos de confianza.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Elemento de interfaz no compatible: $type';
  }

  @override
  String get patcherOutputNaming => 'Nombre de salida';

  @override
  String get patcherNamingSuffix => 'Sufijo (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Nombre del archivo de parche';

  @override
  String get patcherArchiveRom => 'Archivar: la ROM se parchea en el sitio';

  @override
  String get patcherBatchBuild => 'Compilación por lotes';

  @override
  String get patcherBatchHint => 'Crea un parche por cada ROM modificada';

  @override
  String get patcherBatchModified => 'ROM modificadas';

  @override
  String get patcherBatchAddFiles => 'Añadir archivos';

  @override
  String get patcherBatchEmpty => 'Aún no se han añadido ROM modificadas.';

  @override
  String get patcherBatchOutputDir => 'Carpeta de salida';

  @override
  String get patcherBatchRun => 'Compilar parches';

  @override
  String get patcherBatchResults => 'Resultados del lote';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Compilados: $built • Fallidos: $failed';
  }

  @override
  String get patcherAutoDetected => 'detectado automáticamente';

  @override
  String get patcherSspWarning =>
      'Los parches SSP modifican el archivo BIN directamente. ¡Haz una copia de seguridad antes de parchear!';

  @override
  String get patcherOriginalRom => 'ROM original (origen)';

  @override
  String get patcherModifiedRom => 'ROM modificada (destino)';

  @override
  String get patcherOutputPatchFile => 'Archivo de parche de salida';

  @override
  String get patcherCreateButton => 'Crear parche';

  @override
  String get patcherBuildTab => 'Compilar parche';

  @override
  String get patcherBuildSuccess => '¡Parche creado correctamente!';

  @override
  String get patcherSelectOutputFile => 'Seleccionar archivo de salida';

  @override
  String get patcherSelectPatchOutputFile =>
      'Seleccionar archivo de parche de salida';

  @override
  String get presetTitle => 'Preajuste de emulador';

  @override
  String get presetNone => 'Ninguno';

  @override
  String get presetNoneDesc => 'Usa el formato seleccionado en Ajustes.';

  @override
  String get presetAuto => 'Automático (el mejor por consola)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'Imágenes de disco de PS2 -> CHD en modo DVD. Un archivo por juego, rápido de explorar en PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'Imágenes de disco de PS1 -> CHD en modo CD. Los juegos multidisco reciben una lista M3U.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'ISO de PSP -> CSO con bloques de 2048 bytes para PPSSPP y PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'Imágenes de GameCube y Wii -> RVZ (zstd:5). Más pequeñas que ISO y con carga rápida.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'El mejor formato por consola, copiado a las carpetas de EmuDeck/ES-DE.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'El mejor formato por consola, copiado a las carpetas de RetroDECK.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'El mejor formato por consola, copiado a las carpetas de Batocera.';

  @override
  String get deleteSourceAfterConversion =>
      'Eliminar el origen después de convertir';

  @override
  String get settingsDeleteSourceSub =>
      'Solo tras una comprobación de integridad correcta.';

  @override
  String get settingsDeleteSourceWarning =>
      'Aviso: los archivos de origen se eliminan de forma permanente. Mantén copias de seguridad.';

  @override
  String get syncTitle => 'Sincronización con consola portátil';

  @override
  String get syncIntro =>
      'Convierte y copia solo los juegos que faltan a una tarjeta SD o consola portátil. Los archivos de destino existentes se omiten.';

  @override
  String get syncSourceFolder => 'Carpeta de origen';

  @override
  String get syncTargetFolder => 'Carpeta de destino (tarjeta SD)';

  @override
  String get syncFrontend => 'Estructura de carpetas';

  @override
  String get syncPreset => 'Preajuste';

  @override
  String get syncFrontendNone => 'Plana (sin carpetas por consola)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Preferir ediciones de RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'Cuando haya títulos duplicados, conserva la edición que reconoce RA.';

  @override
  String get syncVerifyAfter => 'Verificar después de convertir';

  @override
  String get syncVerifyAfterSub =>
      'Comprueba la salida de CHD/nintool y los datos CSO antes de terminar.';

  @override
  String get syncDeleteSource => 'Eliminar el origen después de sincronizar';

  @override
  String get syncDeleteSourceSub =>
      'Solo tras una comprobación de integridad correcta.';

  @override
  String get syncDeleteSourceWarning =>
      'Aviso: los archivos de origen se eliminan de forma permanente. Mantén copias de seguridad.';

  @override
  String get syncEstimate => 'Estimar';

  @override
  String get syncStart => 'Iniciar sincronización';

  @override
  String get syncChooseFolders =>
      'Elige una carpeta de origen y otra de destino.';

  @override
  String get syncPlanTitle => 'Plan de sincronización';

  @override
  String syncPlanScanned(String count) {
    return 'Archivos escaneados: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Necesario: $required - Libre: $free';
  }

  @override
  String get syncNotEnoughSpace =>
      'No hay suficiente espacio libre en el destino.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Convertidos: $converted - Copiados: $copied - Omitidos: $skipped - Fallidos: $failed';
  }

  @override
  String get syncLastPlan => 'Última estimación';

  @override
  String get syncDeleteConfirmTitle => '¿Eliminar los archivos de origen?';

  @override
  String get syncDeleteConfirmBody =>
      'Los archivos de origen se eliminan solo cuando cada salida supera la verificación. Esto no se puede deshacer.';

  @override
  String get syncDeleteConfirmAction => 'Eliminar orígenes';

  @override
  String get cancel => 'Cancelar';

  @override
  String get close => 'Cerrar';
}
