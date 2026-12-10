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
  String get appSubtitle => 'Suite Universal de Conversión de ROMs';

  @override
  String get convertButton => 'Convertir';

  @override
  String convertButtonWithCount(int count) {
    return 'Convertir ($count Archivos)';
  }

  @override
  String get dropZoneHint => 'Arrastra y suelta archivos ROM aquí';

  @override
  String get dropZoneSubHint => 'o haz clic para explorar';

  @override
  String get settingsTitle => 'Configuración de Conversión';

  @override
  String get outputFormat => 'Formato de Salida';

  @override
  String get compressionLevel => 'Nivel de Compresión';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Alta';

  @override
  String get compressionMax => 'Máxima';

  @override
  String get postProcessing => 'Post-Procesamiento';

  @override
  String get verifyAfterConversion => 'Verificar después de convertir';

  @override
  String get outputDestination => 'Destino de Salida';

  @override
  String get browse => 'Examinar';

  @override
  String get statusWaiting => 'Esperando...';

  @override
  String get statusConverting => 'Convirtiendo...';

  @override
  String get statusDone => 'Hecho';

  @override
  String get statusFailed => 'Fallido';

  @override
  String get settingsScreen => 'Ajustes';

  @override
  String get aboutScreen => 'Acerca de';

  @override
  String get themeScreen => 'Temas';

  @override
  String get errorCoreNotFound =>
      'No se encontró openrom-core. Por favor, vuelve a descargar el ZIP completo.';

  @override
  String get errorUnsupportedFormat =>
      'Este formato de archivo no es compatible.';

  @override
  String get errorDiskSpace =>
      'No hay suficiente espacio en disco para esta conversión.';

  @override
  String get errorToolFailed =>
      'La herramienta de conversión (chdman/maxcso) falló inesperadamente.';

  @override
  String get errorConversionFailed =>
      'La conversión falló. El archivo ROM podría estar dañado.';

  @override
  String get errorFileNotFound =>
      'El archivo de entrada fue movido o eliminado.';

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
  String get errorUnknown => 'Ocurrió un error inesperado.';

  @override
  String get errorDetailsLabel => 'Detalles';

  @override
  String get retryButton => 'Reintentar';

  @override
  String get closeButton => 'Cerrar';

  @override
  String get reportBugButton => 'Reportar Error';

  @override
  String get clearQueue => 'Limpiar Cola';

  @override
  String get removeFile => 'Eliminar';

  @override
  String get openOutputFolder => 'Abrir Carpeta de Salida';

  @override
  String get patcherTitle => 'Parcheador de ROM';

  @override
  String get patcherRomFile => 'Archivo ROM';

  @override
  String get patcherPatchFile => 'Archivo de Parche';

  @override
  String get patcherOutputFile => 'Archivo de Salida';

  @override
  String get patcherSameFolder => 'Misma carpeta que el ROM';

  @override
  String get patcherIgnoreChecksum => 'Ignorar errores de suma de comprobación';

  @override
  String get patcherApplyButton => 'Aplicar Parche';

  @override
  String get patcherSuccess => '¡Parcheado con éxito!';

  @override
  String get patcherFormat => 'Formato';

  @override
  String get patcherChecksumPassed => 'aprobado';

  @override
  String get patcherChecksumSkipped => 'omitido';

  @override
  String get patcherDropHint =>
      'Arrastra y suelta los archivos ROM y parche aquí';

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
  String get compressorDeleteSource => 'Eliminar origen al finalizar';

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
  String get m3uDropHint => 'Arrastre archivos de disco aquí';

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
  String get binMergerTitle => 'Unificador de BIN';

  @override
  String get binMergerCueFile => 'Archivo CUE (multipista)';

  @override
  String binMergerDetected(int count) {
    return 'Detectados: $count archivos BIN';
  }

  @override
  String get binMergerButton => 'Unir BINs';

  @override
  String binMergerSuccess(String filename) {
    return 'Unido: $filename';
  }

  @override
  String get headerRemoverTitle => 'Eliminador de Cabecera';

  @override
  String get headerRemoverSystem => 'Sistema';

  @override
  String get headerRemoverFound => 'Cabecera encontrada';

  @override
  String get headerRemoverNotFound => 'Sin cabecera';

  @override
  String get headerRemoverConfidence => 'Confianza';

  @override
  String get headerRemoverBackup => 'Guardar copia de seguridad (.bak)';

  @override
  String get headerRemoverButton => 'Eliminar Cabecera';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM limpio: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'No se detectó cabecera de copiador.';

  @override
  String get dreamcastTitle => 'Dreamcast';

  @override
  String get dreamcastDcpTab => 'Aplicar DCP';

  @override
  String get dreamcastIpbinTab => 'Editor IP.BIN';

  @override
  String get dreamcastGdiTab => 'Información GDI';

  @override
  String get dreamcastDiscDir => 'Directorio del disco';

  @override
  String get dreamcastDcpFile => 'Archivo de parche DCP';

  @override
  String get dreamcastOutputDir => 'Directorio de salida';

  @override
  String get dreamcastApplyButton => 'Aplicar parche DCP';

  @override
  String get dreamcastApplySuccess => '¡Parche DCP aplicado con éxito!';

  @override
  String get dreamcastIpbinFile => 'Archivo IP.BIN o GDI';

  @override
  String get dreamcastIpbinLoad => 'Cargar';

  @override
  String get dreamcastIpbinSave => 'Guardar cambios';

  @override
  String get dreamcastIpbinTitle => 'Título del juego';

  @override
  String get dreamcastIpbinProductNumber => 'Número de producto';

  @override
  String get dreamcastIpbinVersion => 'Versión';

  @override
  String get dreamcastIpbinDate => 'Fecha de lanzamiento';

  @override
  String get dreamcastIpbinRegion => 'Región';

  @override
  String get dreamcastIpbinRegionJapan => 'Japón';

  @override
  String get dreamcastIpbinRegionUSA => 'EE. UU.';

  @override
  String get dreamcastIpbinRegionEurope => 'Europa';

  @override
  String get dreamcastIpbinVga => 'Habilitar VGA';

  @override
  String get dreamcastIpbinSaveSuccess => '¡IP.BIN guardado con éxito!';

  @override
  String get dreamcastGdiFile => 'Archivo GDI';

  @override
  String get dreamcastGdiLoad => 'Cargar GDI';

  @override
  String get dreamcastGdiTracks => 'Pistas';

  @override
  String get dreamcastGdiTrackNum => 'Pista';

  @override
  String get dreamcastGdiTrackLba => 'LBA';

  @override
  String get dreamcastGdiTrackType => 'Tipo';

  @override
  String get dreamcastGdiTrackSize => 'Tamaño de sector';

  @override
  String get dreamcastGdiTrackFile => 'Archivo';

  @override
  String get dreamcastGdiAudio => 'Audio';

  @override
  String get dreamcastGdiData => 'Datos';

  @override
  String get dreamcastSameFolder => 'Misma carpeta que el origen';

  @override
  String get dreamcastBrowse => 'Examinar';

  @override
  String get onlineFeaturesSection => 'Funciones en línea';

  @override
  String get onlineFeaturesSub =>
      'Todas las funciones son optativas. No se recopilan datos sin su consentimiento.';

  @override
  String get autoUpdateTitle => 'Buscar actualizaciones automáticamente';

  @override
  String get autoUpdateSub =>
      'Comprueba GitHub al iniciar si hay una versión más reciente';

  @override
  String get autoUpdateCheckNow => 'Buscar ahora';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Está actualizado ($version)';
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
      'Habilitar comprobación de hash de RetroAchievements';

  @override
  String get raEnabledSub =>
      'Comprueba si su ROM es compatible antes de cargar';

  @override
  String get raUsername => 'Nombre de usuario';

  @override
  String get raApiKey => 'Clave API';

  @override
  String get raApiKeyHint =>
      'Obtenga su clave en retroachievements.org/settings';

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
  String get commonRemove => 'Eliminar';

  @override
  String get commonInstall => 'Instalar';

  @override
  String get pluginsTabInstalled => 'Complementos instalados 📦';

  @override
  String get pluginsTabStore => 'Tienda de complementos 🌐🛒';

  @override
  String get pluginsTabStudio => 'Crear / Estudio 🛠️';

  @override
  String get pluginsDropTitle => 'Arrastra y suelta aquí un archivo .orplug';

  @override
  String get pluginsDropSubtitle =>
      'Instala herramientas, extensiones y formatos de ROM personalizados';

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
      'Suelta un paquete .orplug arriba o explora los complementos de la comunidad en la Tienda.';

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
      'Mostrando el último catálogo en caché. Vuelve a conectarte para actualizar.';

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
  String get storeNoMatchTitle => 'Ningún complemento coincide con tus filtros';

  @override
  String get storeOfflineBody =>
      'No se pudo contactar con la tienda y no hay copia en caché. Comprueba tu conexión y actualiza.';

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
  String get deepLinkTitle => '¿Instalar complemento desde el enlace?';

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
  String get studioTitle => 'Estudio visual de creación de .orplug';

  @override
  String get studioIntro =>
      'Crea un complemento nuevo o abre una carpeta de proyecto existente.';

  @override
  String get studioNew => 'Nuevo';

  @override
  String get studioOpen => 'Abrir';

  @override
  String get studioRescan => 'Volver a escanear el proyecto';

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
  String get studioRouteHint => 'Añadir ruta (p. ej., ISO -> WUA)';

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
      'Marcadores: bin (ejecutable) · in (entrada) · out (salida) · outdir (dir. de salida) · cue (hoja CUE)';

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
      'Entrada del mercado (pegar en el catálogo de la tienda):';

  @override
  String get studioCopyJson => 'Copiar JSON';

  @override
  String get studioNewProjectTitle => 'Selecciona dónde crear el complemento';

  @override
  String get studioOpenProjectTitle =>
      'Selecciona una carpeta de proyecto de complemento';

  @override
  String get studioDefaultName => 'Mi herramienta';

  @override
  String get themeEditorTitle => 'Editor de temas';

  @override
  String get themeThemeName => 'Nombre del tema';

  @override
  String get themePickWallpaper =>
      'Elegir un fondo de pantalla (GIF, PNG, JPG o WebP)';

  @override
  String get themePickDropzone =>
      'Elegir una ilustración de zona de arrastre (GIF o PNG)';

  @override
  String get themePickFont => 'Elegir una fuente de interfaz (TTF u OTF)';

  @override
  String get themeImportSkinBundle => 'Importar un paquete .orskin';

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
    return 'Skin \"$name\" importada';
  }

  @override
  String themeExported(String path) {
    return 'Exportado a $path';
  }

  @override
  String get themePickColor => 'Elegir color';

  @override
  String get themeHue => 'Matiz';

  @override
  String get themeSaturation => 'Saturación';

  @override
  String get themeValue => 'Valor';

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
  String get themeGeometry => 'Geometría de la skin y fondo';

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
  String get themeLivePreview => 'Vista previa en vivo';

  @override
  String get settingsLanguage => 'Idioma';

  @override
  String get settingsAudioCodec => 'Códec de audio de CD (CHD)';

  @override
  String get settingsCodecFlac => 'Sin pérdida (FLAC) - Recomendado';

  @override
  String get settingsCodecVorbis => 'Máxima compresión (Vorbis)';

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
      'Activar la búsqueda de hashes de Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifica juegos enviando el SHA-1 de la ROM a hasheous.org. Desactivado por defecto; solo se envía el hash del archivo.';

  @override
  String get batchTitle => '¡Lote completado! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Acabas de ahorrar $amount';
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
    return '¡Los $count $_temp0 se procesaron correctamente!';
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
      'No se encontró coincidencia en las bases de datos de preservación.';

  @override
  String get toolsTabCue => 'Editor de CUE';

  @override
  String get toolsTabRenamer => 'Renombrador de ROM';

  @override
  String get toolsTab1g1r => 'Limpiador 1G1R';

  @override
  String get toolsTabHasher => 'Hasher de ROM';

  @override
  String get toolsWatchTitle => 'Carpeta vigilada';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcula CRC32, MD5, SHA-1 y SHA-256 en una sola pasada de streaming.';

  @override
  String get toolsHasherDrop =>
      'Arrastra una ROM aquí o haz clic para examinar';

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
      'Selecciona primero una carpeta de entrada y otra de salida.';

  @override
  String get toolsChooseFolder => 'Elegir carpeta…';

  @override
  String get toolsWatchIntro =>
      'Convierte ROMs automáticamente a medida que llegan a una carpeta.';

  @override
  String get toolsInputFolder => 'Carpeta de entrada';

  @override
  String get toolsOutputFolder => 'Carpeta de salida';

  @override
  String get toolsTargetFormat => 'Formato de destino';

  @override
  String get toolsDeleteSource => 'Eliminar el origen después de la conversión';

  @override
  String get toolsStopWatching => 'Detener vigilancia';

  @override
  String get toolsStartWatching => 'Iniciar vigilancia';

  @override
  String get toolsActive => 'Activo';

  @override
  String get toolsLiveLog => 'Registro en vivo';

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
      'Seleccionar carpeta de ROMs de arcade';

  @override
  String get toolsNoFolderSelected => 'Ninguna carpeta seleccionada';

  @override
  String get toolsAuditArcadeCollection => 'Auditar colección de arcade';

  @override
  String get toolsArcadeIntro =>
      'Audita conjuntos de ROMs de arcade con un MAME XML / Logiqx DAT: comprueba los CRC de los chips, las dependencias de BIOS / padre y las imágenes CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Administrador de Arcade / MAME';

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
  String get toolsRomCollectionFolder => 'Carpeta de colección de ROMs';

  @override
  String get toolsDatLibrary => 'Biblioteca de DAT';

  @override
  String get toolsRomFolder => 'Carpeta de ROMs';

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
    return 'Error de renombrado: $error';
  }

  @override
  String get toolsPreviewRename => 'Vista previa del renombrado';

  @override
  String get toolsRename => 'Renombrar';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Resultados: $matched coincidentes · $unmatched no coincidentes';
  }

  @override
  String get toolsMissingChdDisks => 'Discos CHD faltantes';

  @override
  String get toolsRequiredChdImage => 'imagen CHD requerida';

  @override
  String get settingsPerformance => 'Rendimiento';

  @override
  String get settingsSimdMode => 'Modo SIMD (CHD Turbo)';

  @override
  String get settingsSimdModeSub =>
      'Acelera la creación y extracción de CHD con una compilación de chdman optimizada para SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'Acerca del modo SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'El modo SIMD usa una compilación independiente de chdman-simd en x86_64. Añade una canalización de triple búfer que descomprime los próximos bloques CHD mientras calcula el hash del actual, hashing AVX2 y SHA-NI con despacho en tiempo de ejecución, inflate con zlib-ng y ajustes de FLAC/LZMA. La creación y extracción de CHD suelen ser hasta ~3x más rápidas, mientras que la salida .chd sigue siendo idéntica byte a byte. Las CPU sin AVX2 ni SHA-NI usan automáticamente rutas SSE2 optimizadas. En ARM64, o cuando chdman-simd no está instalado, OpenROM vuelve automáticamente al binario chdman estándar.';

  @override
  String get pluginRunAction => 'Ejecutar';

  @override
  String get pluginRunning => 'Ejecutando...';

  @override
  String pluginRunSuccess(String name) {
    return '$name se completó correctamente';
  }

  @override
  String pluginRunFailed(String error) {
    return 'La acción del complemento falló: $error';
  }

  @override
  String get pluginTrustVerified => 'Editor verificado';

  @override
  String get pluginTrustScript =>
      'Complemento de script — ejecuta código en este dispositivo';

  @override
  String get pluginTrustUnverified => 'Editor no verificado';

  @override
  String get pluginUiTitle => 'Complemento';

  @override
  String get pluginUiDescription => 'Completa los campos y ejecuta una acción.';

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
  String get pluginUiNoUi => 'Este complemento no proporciona una interfaz.';

  @override
  String get pluginUiRequiredFields =>
      'Completa primero los campos obligatorios.';

  @override
  String get pluginUiLog => 'Salida';

  @override
  String pluginUiExitCode(int code) {
    return 'Código de salida: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Este complemento ejecuta un script fuera del entorno de OpenROM. Ejecuta solo complementos de confianza.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Elemento de interfaz no compatible: $type';
  }
}
