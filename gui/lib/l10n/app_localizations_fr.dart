// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for French (`fr`).
class AppLocalizationsFr extends AppLocalizations {
  AppLocalizationsFr([String locale = 'fr']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Suite universelle de conversion de ROM';

  @override
  String get convertButton => 'Convertir';

  @override
  String convertButtonWithCount(int count) {
    return 'Convertir ($count fichiers)';
  }

  @override
  String get dropZoneHint => 'Glissez-déposez des fichiers ROM ici';

  @override
  String get dropZoneSubHint => 'ou cliquez pour parcourir';

  @override
  String get settingsTitle => 'Paramètres de conversion';

  @override
  String get outputFormat => 'Format de sortie';

  @override
  String get compressionLevel => 'Niveau de compression';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Élevé';

  @override
  String get compressionMax => 'Maximum';

  @override
  String get postProcessing => 'Post-traitement';

  @override
  String get verifyAfterConversion => 'Vérifier après la conversion';

  @override
  String get outputDestination => 'Destination de sortie';

  @override
  String get browse => 'Parcourir';

  @override
  String get statusWaiting => 'En attente...';

  @override
  String get statusConverting => 'Conversion en cours...';

  @override
  String get statusDone => 'Terminé';

  @override
  String get statusFailed => 'Échec';

  @override
  String get settingsScreen => 'Paramètres';

  @override
  String get aboutScreen => 'À propos';

  @override
  String get themeScreen => 'Thèmes';

  @override
  String get errorCoreNotFound =>
      'openrom-core est absent du dossier de l\'application.';

  @override
  String get errorUnsupportedFormat =>
      'Ce format ne peut pas être converti vers le format de sortie sélectionné.';

  @override
  String get errorDiskSpace =>
      'Espace disque insuffisant pour terminer cette conversion.';

  @override
  String get errorToolFailed =>
      'L\'outil de conversion (chdman/maxcso) s\'est arrêté de façon inattendue.';

  @override
  String get errorConversionFailed =>
      'La conversion s\'est arrêtée avant la fin.';

  @override
  String get errorFileNotFound =>
      'Le fichier d\'entrée a été déplacé ou supprimé.';

  @override
  String get errorOutputDirNotFound =>
      'Le dossier de sortie sélectionné n\'existe plus.';

  @override
  String get errorPermissionDenied =>
      'OpenROM ne peut pas écrire dans le dossier de sortie.';

  @override
  String get errorCorruptedFile =>
      'Le fichier semble corrompu ou fait 0 octet.';

  @override
  String get errorUnknown =>
      'Une erreur est survenue. Il s\'agit peut-être d\'un bug.';

  @override
  String get errorDetailsLabel => 'Détails';

  @override
  String get errorSandboxPermissionTitle => 'Autorisation Flatpak requise';

  @override
  String get errorSandboxPermission =>
      'OpenROM ne peut pas lire ce chemin dans le bac à sable Flatpak. Accordez l\'accès à ce dossier dans Flatseal, puis réessayez.';

  @override
  String get errorSandboxPermissionActionLabel => 'Ouvrir Flatseal';

  @override
  String get retryButton => 'Réessayer';

  @override
  String get closeButton => 'Fermer';

  @override
  String get reportBugButton => 'Signaler un bug';

  @override
  String get clearQueue => 'Vider la file d\'attente';

  @override
  String get removeFile => 'Supprimer';

  @override
  String get openOutputFolder => 'Ouvrir le dossier de sortie';

  @override
  String get patcherTitle => 'Patchs ROM';

  @override
  String get patcherRomFile => 'Fichier ROM';

  @override
  String get patcherPatchFile => 'Fichier de patch';

  @override
  String get patcherOutputFile => 'Fichier de sortie';

  @override
  String get patcherSameFolder => 'Même dossier que la ROM';

  @override
  String get patcherIgnoreChecksum =>
      'Ignorer les erreurs de somme de contrôle';

  @override
  String get patcherApplyButton => 'Appliquer le patch';

  @override
  String get patcherSuccess => 'Patch appliqué avec succès !';

  @override
  String get patcherFormat => 'Format';

  @override
  String get patcherChecksumPassed => 'réussi';

  @override
  String get patcherChecksumSkipped => 'ignoré';

  @override
  String get patcherQueueTab => 'File de patchs';

  @override
  String get patcherQueueAddPatch => 'Ajouter un patch';

  @override
  String get patcherQueueEmpty =>
      'Ajoutez des patchs pour les appliquer dans l\'ordre.';

  @override
  String get patcherQueueApplyButton => 'Appliquer la file';

  @override
  String patcherQueueSuccess(int count) {
    return '$count patchs appliqués';
  }

  @override
  String get patcherQueueRemove => 'Supprimer';

  @override
  String get patcherQueueMoveUp => 'Monter';

  @override
  String get patcherQueueMoveDown => 'Descendre';

  @override
  String get patcherQueueOverwrite => 'Écraser la ROM source';

  @override
  String get patcherDropHint => 'Déposez ici les fichiers ROM et de patch';

  @override
  String get toolsTitle => 'Outils';

  @override
  String get compressorTitle => 'Compresseur de ROM';

  @override
  String get compressorAddFiles => 'Ajouter des fichiers';

  @override
  String get compressorAddFolder => 'Ajouter un dossier';

  @override
  String get compressorOutputFormat => 'Format de sortie';

  @override
  String get compressorLevel => 'Niveau de compression';

  @override
  String get compressorLevelFast => 'Rapide';

  @override
  String get compressorLevelNormal => 'Normal';

  @override
  String get compressorLevelUltra => 'Ultra';

  @override
  String get compressorDeleteSource => 'Supprimer la source à la fin';

  @override
  String get compressorSameFolder => 'Même dossier que la source';

  @override
  String compressorButton(int count) {
    return 'Compresser ($count fichiers)';
  }

  @override
  String get compressorSkipped => 'Ignoré (déjà compressé)';

  @override
  String get m3uTitle => 'Générateur M3U';

  @override
  String get m3uDropHint => 'Déposez ici les fichiers du disque';

  @override
  String get m3uOutputLabel => 'Dossier de sortie';

  @override
  String get m3uButton => 'Générer la M3U';

  @override
  String m3uSuccess(String filename) {
    return 'Créé : $filename';
  }

  @override
  String get cueGeneratorTitle => 'Générateur CUE';

  @override
  String get cueGeneratorBinFile => 'Fichier BIN';

  @override
  String get cueGeneratorDetectedMode => 'Mode détecté';

  @override
  String get cueGeneratorButton => 'Générer le CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Créé : $filename';
  }

  @override
  String get binMergerTitle => 'Fusion de BIN';

  @override
  String get binMergerCueFile => 'Fichier CUE (multi-pistes)';

  @override
  String binMergerDetected(int count) {
    return 'Détectés : $count fichiers BIN';
  }

  @override
  String get binMergerButton => 'Fusionner les BIN';

  @override
  String binMergerSuccess(String filename) {
    return 'Fusionné : $filename';
  }

  @override
  String get headerRemoverTitle => 'Suppression d\'en-tête';

  @override
  String get headerRemoverSystem => 'Système';

  @override
  String get headerRemoverFound => 'En-tête détecté';

  @override
  String get headerRemoverNotFound => 'Aucun en-tête détecté';

  @override
  String get headerRemoverConfidence => 'Confiance';

  @override
  String get headerRemoverBackup => 'Conserver la sauvegarde (.bak)';

  @override
  String get headerRemoverButton => 'Supprimer l\'en-tête';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM nettoyée : $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Aucun en-tête de copieur détecté.';

  @override
  String get onlineFeaturesSection => 'Fonctionnalités en ligne';

  @override
  String get onlineFeaturesSub =>
      'Toutes les fonctions sont facultatives. Aucune donnée n\'est collectée sans votre accord.';

  @override
  String get autoUpdateTitle => 'Rechercher les mises à jour automatiquement';

  @override
  String get autoUpdateSub =>
      'Vérifie sur GitHub au démarrage si une version plus récente existe';

  @override
  String get autoUpdateCheckNow => 'Vérifier maintenant';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Vous êtes à jour ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Mise à jour disponible : v$version';
  }

  @override
  String get autoUpdateDownload => 'Télécharger';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle =>
      'Activer la vérification du hash RetroAchievements';

  @override
  String get raEnabledSub =>
      'Vérifie si votre ROM est prise en charge avant le chargement';

  @override
  String get raUsername => 'Nom d\'utilisateur';

  @override
  String get raApiKey => 'Clé API';

  @override
  String get raApiKeyHint =>
      'Obtenez votre clé sur retroachievements.org/settings';

  @override
  String get raHashChecking => 'Vérification du hash...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Pris en charge — $title ($count succès)';
  }

  @override
  String get raHashNotFound => '⚠️ Introuvable sur RetroAchievements';

  @override
  String get raSaveCredentials => 'Enregistrer';

  @override
  String get navPatch => 'Patch';

  @override
  String get navTools => 'Outils';

  @override
  String get navPlugins => 'Extensions';

  @override
  String get mediaTypeTitle => 'Type de média non reconnu';

  @override
  String mediaTypeBody(String file) {
    return 'Type de média non reconnu : ce jeu est-il un CD ou un DVD ?\n\nFichier : $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'Annuler';

  @override
  String get commonOk => 'OK';

  @override
  String get commonAdd => 'Ajouter';

  @override
  String get commonDone => 'Terminé';

  @override
  String get commonApply => 'Appliquer';

  @override
  String get commonRemove => 'Supprimer';

  @override
  String get commonInstall => 'Installer';

  @override
  String get pluginsTabInstalled => 'Extensions installées 📦';

  @override
  String get pluginsTabStore => 'Boutique d\'extensions 🌐🛒';

  @override
  String get pluginsTabStudio => 'Créer / Studio 🛠️';

  @override
  String get pluginsDropTitle => 'Glissez ici une archive .orplug';

  @override
  String get pluginsDropSubtitle =>
      'Installez des outils ROM, des extensions et des formats personnalisés';

  @override
  String get pluginsBrowse => 'Parcourir les fichiers .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Extensions installées ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Aucune extension installée pour l\'instant';

  @override
  String get pluginsEmptyBody =>
      'Déposez un paquet .orplug ci-dessus ou explorez les extensions de la communauté dans la boutique.';

  @override
  String get pluginsUninstall => 'Désinstaller';

  @override
  String get pluginsUninstallTitle => 'Désinstaller l\'extension';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'Voulez-vous vraiment désinstaller « $name » ($id) ?';
  }

  @override
  String get pluginsInstallFailed => 'Échec de l\'installation';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name est déjà installé';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name installé';
  }

  @override
  String get storeTitle => 'Place de marché des extensions';

  @override
  String get storeRefresh => 'Actualiser le catalogue';

  @override
  String get storeSubtitleLive =>
      'Extensions officielles et communautaires, servies en direct depuis la boutique.';

  @override
  String get storeSubtitleCached =>
      'Affichage du dernier catalogue en cache. Reconnectez-vous pour actualiser.';

  @override
  String get storeBadgeLive => 'En direct';

  @override
  String get storeBadgeOffline => 'Hors ligne';

  @override
  String get storeSearchHint => 'Rechercher des extensions, éditeurs, routes…';

  @override
  String get storeAll => 'Tout';

  @override
  String get storeOfflineTitle => 'ROMéo est hors ligne';

  @override
  String get storeEmptyTitle => 'Aucune extension publiée pour l\'instant';

  @override
  String get storeNoMatchTitle => 'Aucune extension ne correspond aux filtres';

  @override
  String get storeOfflineBody =>
      'La boutique est injoignable et aucune copie n\'est en cache. Vérifiez votre connexion et actualisez.';

  @override
  String get storeEmptyBody =>
      'Revenez bientôt — de nouvelles extensions arrivent souvent.';

  @override
  String get storeNoMatchBody =>
      'Essayez un autre terme ou une autre catégorie.';

  @override
  String get storeVerifiedPublisher => 'Éditeur vérifié';

  @override
  String get storeInstalled => 'Installé';

  @override
  String storeByPublisher(String name) {
    return 'par $name';
  }

  @override
  String storeCoreMin(String version) {
    return 'cœur ≥ $version';
  }

  @override
  String get deepLinkTitle => 'Installer l\'extension depuis le lien ?';

  @override
  String get deepLinkBody =>
      'Un lien openrom:// souhaite installer une extension. Vérifiez-la avant de continuer.';

  @override
  String get deepLinkPlugin => 'Extension';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Version';

  @override
  String get deepLinkPublisher => 'Éditeur';

  @override
  String get deepLinkCategory => 'Catégorie';

  @override
  String get deepLinkRequiresCore => 'Cœur requis';

  @override
  String get deepLinkVerified =>
      'Le téléchargement est vérifié avec le SHA-256 publié avant l\'installation.';

  @override
  String get deepLinkNotFoundTitle => 'Extension introuvable';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Aucune extension avec l\'ID « $id » n\'a été trouvée dans le catalogue.';
  }

  @override
  String get studioTitle => 'Studio visuel de création .orplug';

  @override
  String get studioIntro =>
      'Créez une extension ou ouvrez un dossier de projet existant.';

  @override
  String get studioNew => 'Nouveau';

  @override
  String get studioOpen => 'Ouvrir';

  @override
  String get studioRescan => 'Réanalyser le projet';

  @override
  String get studioIdentity => 'Identité';

  @override
  String get studioPluginId => 'ID de l\'extension';

  @override
  String get studioDisplayName => 'Nom affiché';

  @override
  String get studioVersion => 'Version (SemVer)';

  @override
  String get studioMinCore => 'Version minimale du cœur';

  @override
  String get studioCategory => 'Catégorie';

  @override
  String get studioPublisher => 'Éditeur';

  @override
  String get studioPublisherId => 'ID de l\'éditeur';

  @override
  String get studioPublisherName => 'Nom de l\'éditeur';

  @override
  String get studioVerified => 'Vérifié';

  @override
  String get studioVerifiedTip =>
      'Les éditeurs vérifiés obtiennent la coche bleue dans la boutique';

  @override
  String get studioDescriptionRoutes => 'Description et routes';

  @override
  String get studioDescription => 'Description';

  @override
  String get studioRouteHint => 'Ajouter une route (ex. ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Aucune route pour l\'instant.';

  @override
  String get studioBinaries => 'Binaires';

  @override
  String get studioBinariesHelp =>
      'Joignez un exécutable par plateforme. Les hashes SHA-256 sont calculés automatiquement à l\'enregistrement ou à la compilation.';

  @override
  String get studioNotSet => 'non défini';

  @override
  String get studioReplace => 'Remplacer';

  @override
  String get studioExecutionArgs => 'Arguments d\'exécution';

  @override
  String get studioPlaceholders =>
      'Espaces réservés : bin (exécutable) · in (entrée) · out (sortie) · outdir (dossier de sortie) · cue (feuille CUE)';

  @override
  String get studioArgsTemplate => 'Modèle d\'arguments';

  @override
  String get studioBuild => 'Compiler';

  @override
  String get studioSaveManifest => 'Enregistrer le manifeste';

  @override
  String get studioValidate => 'Valider';

  @override
  String get studioBuildPackage => 'Compiler le .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Dernière compilation : $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Copier le JSON de la place de marché';

  @override
  String get studioMarketplaceCopied => 'JSON de la place de marché copié';

  @override
  String get studioManifestValid => 'Le manifeste est valide';

  @override
  String get studioValidationIssues => 'Problèmes de validation';

  @override
  String get studioBuiltTitle => '.orplug compilé';

  @override
  String get studioArchive => 'Archive';

  @override
  String get studioSize => 'Taille';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes octets';
  }

  @override
  String get studioMarketplaceEntry =>
      'Entrée de la place de marché (à coller dans le catalogue) :';

  @override
  String get studioCopyJson => 'Copier le JSON';

  @override
  String get studioNewProjectTitle => 'Choisissez où créer l\'extension';

  @override
  String get studioOpenProjectTitle =>
      'Choisissez un dossier de projet d\'extension';

  @override
  String get studioDefaultName => 'Mon outil';

  @override
  String get themeEditorTitle => 'Éditeur de thème';

  @override
  String get themeThemeName => 'Nom du thème';

  @override
  String get themePickWallpaper =>
      'Choisir un fond d\'écran (GIF, PNG, JPG ou WebP)';

  @override
  String get themePickDropzone =>
      'Choisir une illustration de dépôt (GIF ou PNG)';

  @override
  String get themePickFont => 'Choisir une police d\'interface (TTF ou OTF)';

  @override
  String get themeImportSkinBundle => 'Importer un paquet .orskin';

  @override
  String get themeExportSkinBundle => 'Exporter un paquet .orskin';

  @override
  String get themeImportShort => 'Importer .orskin';

  @override
  String get themeExportShort => 'Exporter .orskin';

  @override
  String themeImportFailed(String error) {
    return 'Échec de l\'import : $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Échec de l\'export : $error';
  }

  @override
  String themeImported(String name) {
    return 'Thème « $name » importé';
  }

  @override
  String themeExported(String path) {
    return 'Exporté vers $path';
  }

  @override
  String get themePickColor => 'Choisir une couleur';

  @override
  String get themeHue => 'Teinte';

  @override
  String get themeSaturation => 'Saturation';

  @override
  String get themeValue => 'Luminosité';

  @override
  String get themeColors => 'Couleurs';

  @override
  String get themeBackground => 'Arrière-plan';

  @override
  String get themeSurface => 'Surface';

  @override
  String get themeAccent => 'Accent';

  @override
  String get themeTextPrimary => 'Texte principal';

  @override
  String get themeTextSecondary => 'Texte secondaire';

  @override
  String get themeSidebarBg => 'Fond de la barre latérale';

  @override
  String get themeCardBg => 'Fond des cartes';

  @override
  String get themeTerminalBg => 'Fond du terminal';

  @override
  String get themeTerminalText => 'Texte du terminal';

  @override
  String get themeGeometry => 'Géométrie du thème et fond d\'écran';

  @override
  String get themeCornerRadius => 'Rayon des angles';

  @override
  String get themeWallpaperOpacity => 'Opacité du fond';

  @override
  String get themeWallpaperBlur => 'Flou du fond';

  @override
  String get themeChooseWallpaper => 'Choisir le fond d\'écran';

  @override
  String get themeChooseDropzone => 'Choisir la zone de dépôt';

  @override
  String get themeChooseFont => 'Choisir la police';

  @override
  String get themeSidebarTabs => 'Onglets de la barre latérale';

  @override
  String get themeSidebarTabsHelp =>
      'Décochez un onglet pour le masquer de la barre latérale et de la navigation.';

  @override
  String get themeSaveTheme => 'Enregistrer le thème';

  @override
  String get themeLivePreview => 'Aperçu en direct';

  @override
  String get settingsLanguage => 'Langue';

  @override
  String get settingsAudioCodec => 'Codec audio CD (CHD)';

  @override
  String get settingsCodecFlac => 'Sans perte (FLAC) – recommandé';

  @override
  String get settingsCodecVorbis => 'Compression maximale (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Lance chdman verify sur les fichiers CHD nouvellement créés';

  @override
  String get settingsSameFolder => 'Même dossier que le fichier source';

  @override
  String get settingsSelectDir => 'Choisir un dossier...';

  @override
  String get settingsThemeSystem => 'Système';

  @override
  String get settingsThemeLight => 'Clair';

  @override
  String get settingsThemeDark => 'Sombre';

  @override
  String get settingsUpdateError =>
      'Erreur lors de la recherche de mises à jour';

  @override
  String get settingsRaSaved => 'Identifiants RetroAchievements enregistrés';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Activer la recherche de hash Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifie les jeux en transmettant le SHA-1 de la ROM à hasheous.org. Désactivé par défaut ; seul le hash du fichier est envoyé.';

  @override
  String get batchTitle => 'Lot terminé ! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Vous avez économisé $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'jeux',
      one: 'jeu',
    );
    return '(réduction de $percent) sur $count $_temp0 !';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'fichiers',
      one: 'fichier',
    );
    return 'Les $count $_temp0 ont été traités avec succès !';
  }

  @override
  String get batchAwesome => 'Génial !';

  @override
  String get hasheousUnknown => 'Titre inconnu';

  @override
  String hasheousMore(int count) {
    return '+ $count de plus';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'Vérifié dans $source';
  }

  @override
  String get hasheousNoMatch =>
      'Aucune correspondance dans les bases de préservation.';

  @override
  String get toolsTabCue => 'Éditeur CUE';

  @override
  String get toolsTabRenamer => 'Renommeur de ROM';

  @override
  String get toolsTab1g1r => 'Nettoyeur 1G1R';

  @override
  String get toolsTabHasher => 'Outil de hash ROM';

  @override
  String get toolsWatchTitle => 'Dossier surveillé';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcule CRC32, MD5, SHA-1 et SHA-256 en une seule passe continue.';

  @override
  String get toolsHasherDrop => 'Glissez une ROM ici ou cliquez pour parcourir';

  @override
  String get toolsChooseFile => 'Choisir un fichier';

  @override
  String get toolsComputeHashes => 'Calculer les hashes';

  @override
  String get toolsResults => 'Résultats';

  @override
  String get toolsCopyAll => 'Tout copier';

  @override
  String get toolsFileSize => 'Taille du fichier';

  @override
  String get toolsIdentifying => 'Identification…';

  @override
  String get toolsIdentifyGame => 'Identifier le jeu (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Envoie le SHA-1 du fichier à hasheous.org. À activer dans Paramètres → Fonctionnalités en ligne.';

  @override
  String get toolsWatchStopped => 'Surveillance arrêtée.';

  @override
  String get toolsWatchNeedFolders =>
      'Sélectionnez d\'abord un dossier d\'entrée et un dossier de sortie.';

  @override
  String get toolsChooseFolder => 'Choisir un dossier…';

  @override
  String get toolsWatchIntro =>
      'Convertissez automatiquement les ROM dès qu\'elles arrivent dans un dossier.';

  @override
  String get toolsInputFolder => 'Dossier d\'entrée';

  @override
  String get toolsOutputFolder => 'Dossier de sortie';

  @override
  String get toolsTargetFormat => 'Format cible';

  @override
  String get toolsDeleteSource => 'Supprimer la source après la conversion';

  @override
  String get toolsStopWatching => 'Arrêter la surveillance';

  @override
  String get toolsStartWatching => 'Démarrer la surveillance';

  @override
  String get toolsActive => 'Actif';

  @override
  String get toolsLiveLog => 'Journal en direct';

  @override
  String get toolsNoActivity => 'Aucune activité pour l\'instant.';

  @override
  String themeSaved(String name) {
    return 'Thème « $name » enregistré !';
  }

  @override
  String get toolsClearCompleted => 'Effacer les éléments terminés';

  @override
  String get toolsOpenCue => 'Ouvrir .cue';

  @override
  String get toolsSave => 'Enregistrer';

  @override
  String get toolsSelectMameDat => 'Choisir un fichier MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'Aucun DAT sélectionné';

  @override
  String get toolsSelectArcadeRomsFolder => 'Choisir le dossier de ROM arcade';

  @override
  String get toolsNoFolderSelected => 'Aucun dossier sélectionné';

  @override
  String get toolsAuditArcadeCollection => 'Auditer la collection arcade';

  @override
  String get toolsArcadeIntro =>
      'Audite les sets de ROM arcade par rapport à un MAME XML / Logiqx DAT — vérifie les CRC des puces, les dépendances BIOS/parent et les images CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Gestionnaire arcade / MAME';

  @override
  String get toolsAuditingCollection => 'Audit de la collection…';

  @override
  String toolsAuditFailed(String error) {
    return 'Échec de l\'audit : $error';
  }

  @override
  String get toolsSelectFolder => 'Choisir un dossier';

  @override
  String get toolsImportDat => 'Importer un DAT';

  @override
  String get toolsRomCollectionFolder => 'Dossier de la collection de ROM';

  @override
  String get toolsDatLibrary => 'Bibliothèque DAT';

  @override
  String get toolsRomFolder => 'Dossier ROM';

  @override
  String get toolsScan => 'Analyser';

  @override
  String get toolsDryRun => 'Simulation';

  @override
  String get toolsDryRunPreview => 'Simulation / Aperçu';

  @override
  String get toolsNoDatsImported =>
      'Aucun DAT importé pour l\'instant. Importez un fichier DAT No-Intro ou Redump.';

  @override
  String get toolsRegionPriorityOrder => 'Ordre de priorité des régions';

  @override
  String get toolsDatImported => 'DAT importé avec succès';

  @override
  String toolsImportFailed(String error) {
    return 'Échec de l\'import : $error';
  }

  @override
  String get toolsScanning => 'Analyse en cours...';

  @override
  String toolsScanFailed(String error) {
    return 'Échec de l\'analyse : $error';
  }

  @override
  String get toolsSimulating => 'Simulation...';

  @override
  String get toolsRenaming => 'Renommage...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count fichiers seraient renommés (simulation)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count fichiers renommés avec succès';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Échec du renommage : $error';
  }

  @override
  String get toolsPreviewRename => 'Aperçu du renommage';

  @override
  String get toolsRename => 'Renommer';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Résultats : $matched associés · $unmatched non associés';
  }

  @override
  String get toolsMissingChdDisks => 'Disques CHD manquants';

  @override
  String get toolsRequiredChdImage => 'image CHD requise';

  @override
  String get settingsPerformance => 'Performances';

  @override
  String get settingsSimdMode => 'Mode SIMD (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'Accélérez la création et l\'extraction CHD avec une compilation chdman optimisée SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'À propos du mode SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'Le mode SIMD utilise une compilation chdman-simd distincte sur x86_64. Il ajoute un pipeline à triple tampon qui décompresse les blocs CHD à venir pendant le hachage du bloc courant, un hachage AVX2 et SHA-NI réparti à l\'exécution, l\'inflate zlib-ng et un réglage FLAC/LZMA. La création et l\'extraction CHD sont généralement jusqu\'à ~3x plus rapides, tandis que la sortie .chd reste identique octet pour octet. Les processeurs sans AVX2 ni SHA-NI utilisent automatiquement des chemins SSE2 optimisés. Sur ARM64, ou si chdman-simd n\'est pas installé, OpenROM revient automatiquement au chdman standard.';

  @override
  String get pluginRunAction => 'Exécuter';

  @override
  String get pluginRunning => 'Exécution...';

  @override
  String pluginRunSuccess(String name) {
    return '$name terminé avec succès';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Échec de l\'action de l\'extension : $error';
  }

  @override
  String get pluginTrustVerified => 'Éditeur vérifié';

  @override
  String get pluginTrustScript =>
      'Extension de script — exécute du code sur cet appareil';

  @override
  String get pluginTrustUnverified => 'Éditeur non vérifié';

  @override
  String get pluginUiTitle => 'Extension';

  @override
  String get pluginUiDescription =>
      'Remplissez les champs et lancez une action.';

  @override
  String get pluginUiSelectFile => 'Choisir un fichier';

  @override
  String get pluginUiSelectFiles => 'Choisir des fichiers';

  @override
  String get pluginUiSaveFile => 'Choisir le fichier de sortie';

  @override
  String get pluginUiSelectFolder => 'Choisir un dossier';

  @override
  String get pluginUiOutputDir => 'Dossier de sortie';

  @override
  String get pluginUiChooseOption => 'Choisissez une option';

  @override
  String get pluginUiRequired => 'Obligatoire';

  @override
  String get pluginUiRun => 'Lancer l\'action';

  @override
  String get pluginUiNoUi => 'Cette extension ne fournit pas d\'interface.';

  @override
  String get pluginUiRequiredFields =>
      'Remplissez d\'abord les champs obligatoires.';

  @override
  String get pluginUiLog => 'Sortie';

  @override
  String pluginUiExitCode(int code) {
    return 'Code de sortie : $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Cette extension exécute un script hors du bac à sable d\'OpenROM. N\'exécutez que des extensions de confiance.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Élément d\'interface non pris en charge : $type';
  }

  @override
  String get patcherOutputNaming => 'Nom de sortie';

  @override
  String get patcherNamingSuffix => 'Suffixe (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Nom du fichier de patch';

  @override
  String get patcherArchiveRom => 'Archiver — la ROM est patchée sur place';

  @override
  String get patcherBatchBuild => 'Compilation par lot';

  @override
  String get patcherBatchHint => 'Créez un patch par ROM modifiée';

  @override
  String get patcherBatchModified => 'ROM modifiées';

  @override
  String get patcherBatchAddFiles => 'Ajouter des fichiers';

  @override
  String get patcherBatchEmpty =>
      'Aucune ROM modifiée ajoutée pour l\'instant.';

  @override
  String get patcherBatchOutputDir => 'Dossier de sortie';

  @override
  String get patcherBatchRun => 'Compiler les patchs';

  @override
  String get patcherBatchResults => 'Résultats du lot';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Compilés : $built • Échecs : $failed';
  }

  @override
  String get patcherAutoDetected => 'détecté automatiquement';

  @override
  String get patcherSspWarning =>
      'Les correctifs SSP modifient directement le fichier BIN. Faites une copie de sauvegarde avant d’appliquer le correctif !';

  @override
  String get patcherOriginalRom => 'ROM originale (source)';

  @override
  String get patcherModifiedRom => 'ROM modifiée (cible)';

  @override
  String get patcherOutputPatchFile => 'Fichier de correctif de sortie';

  @override
  String get patcherCreateButton => 'Créer le correctif';

  @override
  String get patcherBuildTab => 'Compiler le correctif';

  @override
  String get patcherBuildSuccess => 'Correctif créé avec succès !';

  @override
  String get patcherSelectOutputFile => 'Sélectionner le fichier de sortie';

  @override
  String get patcherSelectPatchOutputFile =>
      'Sélectionner le fichier de correctif de sortie';

  @override
  String get presetTitle => 'Préréglage d\'émulateur';

  @override
  String get presetNone => 'Aucun';

  @override
  String get presetNoneDesc =>
      'Utilise le format sélectionné dans les paramètres.';

  @override
  String get presetAuto => 'Automatique (le meilleur par console)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'Images disque PS2 -> CHD en mode DVD. Un fichier par jeu, rapide à parcourir dans PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'Images disque PS1 -> CHD en mode CD. Les jeux multi-disques reçoivent une liste M3U.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'ISO PSP -> CSO avec blocs de 2048 octets pour PPSSPP et PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'Images GameCube et Wii -> RVZ (zstd:5). Plus petites que l\'ISO et au chargement rapide.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Meilleur format par console, copié dans les dossiers EmuDeck/ES-DE.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Meilleur format par console, copié dans les dossiers RetroDECK.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Meilleur format par console, copié dans les dossiers Batocera.';

  @override
  String get deleteSourceAfterConversion =>
      'Supprimer la source après la conversion';

  @override
  String get settingsDeleteSourceSub =>
      'Uniquement après une vérification d\'intégrité réussie.';

  @override
  String get settingsDeleteSourceWarning =>
      'Attention : les fichiers sources sont supprimés définitivement. Conservez des sauvegardes.';

  @override
  String get syncTitle => 'Synchronisation console portable';

  @override
  String get syncIntro =>
      'Convertissez et copiez uniquement les jeux manquants vers une carte SD ou une console portable. Les fichiers cibles existants sont ignorés.';

  @override
  String get syncSourceFolder => 'Dossier source';

  @override
  String get syncTargetFolder => 'Dossier cible (carte SD)';

  @override
  String get syncFrontend => 'Structure des dossiers';

  @override
  String get syncPreset => 'Préréglage';

  @override
  String get syncFrontendNone => 'Plate (sans dossiers par console)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Préférer les éditions RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'En cas de titres en double, conservez l\'édition reconnue par RA.';

  @override
  String get syncVerifyAfter => 'Vérifier après la conversion';

  @override
  String get syncVerifyAfterSub =>
      'Vérifie la sortie CHD/nintool et les données CSO avant de terminer.';

  @override
  String get syncDeleteSource => 'Supprimer la source après la synchronisation';

  @override
  String get syncDeleteSourceSub =>
      'Uniquement après une vérification d\'intégrité réussie.';

  @override
  String get syncDeleteSourceWarning =>
      'Attention : les fichiers sources sont supprimés définitivement. Conservez des sauvegardes.';

  @override
  String get syncEstimate => 'Estimer';

  @override
  String get syncStart => 'Démarrer la synchronisation';

  @override
  String get syncChooseFolders =>
      'Choisissez un dossier source et un dossier cible.';

  @override
  String get syncPlanTitle => 'Plan de synchronisation';

  @override
  String syncPlanScanned(String count) {
    return 'Fichiers analysés : $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Requis : $required - Libre : $free';
  }

  @override
  String get syncNotEnoughSpace => 'Espace libre insuffisant sur la cible.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Convertis : $converted - Copiés : $copied - Ignorés : $skipped - Échecs : $failed';
  }

  @override
  String get syncLastPlan => 'Dernière estimation';

  @override
  String get syncDeleteConfirmTitle => 'Supprimer les fichiers sources ?';

  @override
  String get syncDeleteConfirmBody =>
      'Les fichiers sources ne sont supprimés qu\'après vérification de chaque sortie. Cette action est irréversible.';

  @override
  String get syncDeleteConfirmAction => 'Supprimer les sources';

  @override
  String get cancel => 'Annuler';

  @override
  String get close => 'Fermer';
}
