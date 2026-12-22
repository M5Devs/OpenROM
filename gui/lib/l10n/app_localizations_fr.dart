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
  String get appSubtitle => 'Suite Universelle de Conversion de ROMs';

  @override
  String get convertButton => 'Convertir';

  @override
  String convertButtonWithCount(int count) {
    return 'Convertir ($count Fichiers)';
  }

  @override
  String get dropZoneHint => 'Glissez & déposez des fichiers ROM ici';

  @override
  String get dropZoneSubHint => 'ou Cliquez pour parcourir';

  @override
  String get settingsTitle => 'Paramètres de Conversion';

  @override
  String get outputFormat => 'Format de Sortie';

  @override
  String get compressionLevel => 'Niveau de Compression';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Élevé';

  @override
  String get compressionMax => 'Maximum';

  @override
  String get postProcessing => 'Post-Traitement';

  @override
  String get verifyAfterConversion => 'Vérifier après la conversion';

  @override
  String get outputDestination => 'Destination de Sortie';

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
      'openrom-core introuvable. Veuillez télécharger à nouveau le ZIP complet.';

  @override
  String get errorUnsupportedFormat =>
      'Ce format de fichier n\'est pas pris en charge.';

  @override
  String get errorDiskSpace =>
      'Espace disque insuffisant pour cette conversion.';

  @override
  String get errorToolFailed =>
      'L\'outil de conversion (chdman/maxcso) a quitté de manière inattendue.';

  @override
  String get errorConversionFailed =>
      'La conversion a échoué. Le fichier ROM est peut-être corrompu.';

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
      'Le fichier semble être corrompu ou fait 0 octet.';

  @override
  String get errorUnknown => 'Une erreur inattendue est survenue.';

  @override
  String get errorDetailsLabel => 'Détails';

  @override
  String get errorSandboxPermissionTitle => 'Autorisation Flatpak requise';

  @override
  String get errorSandboxPermission =>
      'OpenROM ne peut pas lire ce chemin dans le bac à sable Flatpak. Autorisez l\'accès à ce dossier dans Flatseal, puis réessayez.';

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
  String get patcherTitle => 'Patcheur de ROM';

  @override
  String get patcherRomFile => 'Fichier ROM';

  @override
  String get patcherPatchFile => 'Fichier de Patch';

  @override
  String get patcherOutputFile => 'Fichier de Sortie';

  @override
  String get patcherSameFolder => 'Même dossier que le ROM';

  @override
  String get patcherIgnoreChecksum =>
      'Ignorer les erreurs de somme de contrôle';

  @override
  String get patcherApplyButton => 'Appliquer le Patch';

  @override
  String get patcherSuccess => 'Patché avec succès !';

  @override
  String get patcherFormat => 'Format';

  @override
  String get patcherChecksumPassed => 'réussi';

  @override
  String get patcherChecksumSkipped => 'ignoré';

  @override
  String get patcherQueueTab => 'File de correctifs';

  @override
  String get patcherQueueAddPatch => 'Ajouter un correctif';

  @override
  String get patcherQueueEmpty =>
      'Ajoutez des correctifs pour les appliquer dans l\'ordre.';

  @override
  String get patcherQueueApplyButton => 'Appliquer la file';

  @override
  String patcherQueueSuccess(int count) {
    return 'Correctifs appliqués : $count';
  }

  @override
  String get patcherQueueRemove => 'Retirer';

  @override
  String get patcherQueueMoveUp => 'Monter';

  @override
  String get patcherQueueMoveDown => 'Descendre';

  @override
  String get patcherQueueOverwrite => 'Écraser la ROM source';

  @override
  String get patcherDropHint => 'Déposez les fichiers ROM et Patch ici';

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
  String get compressorDeleteSource => 'Supprimer la source après fin';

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
  String get m3uDropHint => 'Déposez les fichiers de disque ici';

  @override
  String get m3uOutputLabel => 'Dossier de sortie';

  @override
  String get m3uButton => 'Générer M3U';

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
  String get cueGeneratorButton => 'Générer CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Créé : $filename';
  }

  @override
  String get binMergerTitle => 'Fusionneur de BIN';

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
  String get headerRemoverTitle => 'Suppresseur d\'En-tête';

  @override
  String get headerRemoverSystem => 'Système';

  @override
  String get headerRemoverFound => 'En-tête trouvé';

  @override
  String get headerRemoverNotFound => 'Aucun en-tête trouvé';

  @override
  String get headerRemoverConfidence => 'Confiance';

  @override
  String get headerRemoverBackup => 'Conserver la sauvegarde (.bak)';

  @override
  String get headerRemoverButton => 'Supprimer l\'En-tête';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM propre : $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Aucun en-tête de copieur détecté.';

  @override
  String get onlineFeaturesSection => 'Fonctionnalités en ligne';

  @override
  String get onlineFeaturesSub =>
      'Toutes les fonctionnalités sont optionnelles. Aucune donnée n\'est collectée sans votre consentement.';

  @override
  String get autoUpdateTitle => 'Vérifier les mises à jour automatiquement';

  @override
  String get autoUpdateSub =>
      'Vérifie GitHub au démarrage pour une version plus récente';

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
  String get raHashNotFound => '⚠️ Non trouvé sur RetroAchievements';

  @override
  String get raSaveCredentials => 'Enregistrer';

  @override
  String get navPatch => 'Patch';

  @override
  String get navTools => 'Outils';

  @override
  String get navPlugins => 'Plugins';

  @override
  String get mediaTypeTitle => 'Type de support non reconnu';

  @override
  String mediaTypeBody(String file) {
    return 'Type de support non reconnu : ce jeu est-il un CD ou un DVD ?\n\nFichier : $file';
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
  String get pluginsTabInstalled => 'Plugins installés 📦';

  @override
  String get pluginsTabStore => 'Boutique de plugins 🌐🛒';

  @override
  String get pluginsTabStudio => 'Créer / Studio 🛠️';

  @override
  String get pluginsDropTitle => 'Glissez-déposez une archive .orplug ici';

  @override
  String get pluginsDropSubtitle =>
      'Installez des outils, extensions et formats de ROM personnalisés';

  @override
  String get pluginsBrowse => 'Parcourir un fichier .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Plugins installés ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Aucun plugin installé pour l\'instant';

  @override
  String get pluginsEmptyBody =>
      'Déposez un paquet .orplug ci-dessus ou explorez les plugins de la communauté dans la Boutique.';

  @override
  String get pluginsUninstall => 'Désinstaller';

  @override
  String get pluginsUninstallTitle => 'Désinstaller le plugin';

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
  String get storeTitle => 'Marché des plugins';

  @override
  String get storeRefresh => 'Actualiser le catalogue';

  @override
  String get storeSubtitleLive =>
      'Plugins officiels et communautaires, servis en direct depuis la boutique.';

  @override
  String get storeSubtitleCached =>
      'Affichage du dernier catalogue en cache. Reconnectez-vous pour actualiser.';

  @override
  String get storeBadgeLive => 'En direct';

  @override
  String get storeBadgeOffline => 'Hors ligne';

  @override
  String get storeSearchHint => 'Rechercher des plugins, éditeurs, routes…';

  @override
  String get storeAll => 'Tous';

  @override
  String get storeOfflineTitle => 'ROMéo est hors ligne';

  @override
  String get storeEmptyTitle => 'Aucun plugin publié pour l\'instant';

  @override
  String get storeNoMatchTitle => 'Aucun plugin ne correspond à vos filtres';

  @override
  String get storeOfflineBody =>
      'La boutique est inaccessible et aucune copie en cache n\'existe. Vérifiez votre connexion et actualisez.';

  @override
  String get storeEmptyBody =>
      'Revenez bientôt — de nouveaux plugins arrivent souvent.';

  @override
  String get storeNoMatchBody =>
      'Essayez un autre terme de recherche ou une autre catégorie.';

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
    return 'noyau ≥ $version';
  }

  @override
  String get deepLinkTitle => 'Installer le plugin depuis le lien ?';

  @override
  String get deepLinkBody =>
      'Un lien openrom:// souhaite installer un plugin. Vérifiez-le avant de continuer.';

  @override
  String get deepLinkPlugin => 'Plugin';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Version';

  @override
  String get deepLinkPublisher => 'Éditeur';

  @override
  String get deepLinkCategory => 'Catégorie';

  @override
  String get deepLinkRequiresCore => 'Nécessite le noyau';

  @override
  String get deepLinkVerified =>
      'Le téléchargement est vérifié par rapport au SHA-256 publié avant l\'installation.';

  @override
  String get deepLinkNotFoundTitle => 'Plugin introuvable';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Aucun plugin avec l\'ID « $id » n\'a été trouvé dans le catalogue de la boutique.';
  }

  @override
  String get studioTitle => 'Studio visuel de création .orplug';

  @override
  String get studioIntro =>
      'Créez un nouveau plugin ou ouvrez un dossier de projet existant.';

  @override
  String get studioNew => 'Nouveau';

  @override
  String get studioOpen => 'Ouvrir';

  @override
  String get studioRescan => 'Réanalyser le projet';

  @override
  String get studioIdentity => 'Identité';

  @override
  String get studioPluginId => 'ID du plugin';

  @override
  String get studioDisplayName => 'Nom affiché';

  @override
  String get studioVersion => 'Version (SemVer)';

  @override
  String get studioMinCore => 'Version minimale du noyau';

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
      'Joignez un exécutable par plateforme. Les hachages SHA-256 sont calculés automatiquement lors de l\'enregistrement ou de la compilation.';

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
  String get studioBuildPackage => 'Compiler .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Dernière compilation : $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Copier le JSON du marché';

  @override
  String get studioMarketplaceCopied => 'JSON du marché copié';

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
      'Entrée du marché (à coller dans le catalogue de la boutique) :';

  @override
  String get studioCopyJson => 'Copier le JSON';

  @override
  String get studioNewProjectTitle => 'Choisissez où créer le plugin';

  @override
  String get studioOpenProjectTitle =>
      'Sélectionnez un dossier de projet de plugin';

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
      'Choisir une illustration de zone de dépôt (GIF ou PNG)';

  @override
  String get themePickFont => 'Choisir une police d\'interface (TTF ou OTF)';

  @override
  String get themeImportSkinBundle => 'Importer un paquet .orskin';

  @override
  String get themeExportSkinBundle => 'Exporter le paquet .orskin';

  @override
  String get themeImportShort => 'Importer .orskin';

  @override
  String get themeExportShort => 'Exporter .orskin';

  @override
  String themeImportFailed(String error) {
    return 'Échec de l\'importation : $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Échec de l\'exportation : $error';
  }

  @override
  String themeImported(String name) {
    return 'Skin « $name » importé';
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
  String get themeValue => 'Valeur';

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
  String get themeGeometry => 'Géométrie du skin et fond d\'écran';

  @override
  String get themeCornerRadius => 'Rayon des coins';

  @override
  String get themeWallpaperOpacity => 'Opacité du fond d\'écran';

  @override
  String get themeWallpaperBlur => 'Flou du fond d\'écran';

  @override
  String get themeChooseWallpaper => 'Choisir un fond d\'écran';

  @override
  String get themeChooseDropzone => 'Choisir une zone de dépôt';

  @override
  String get themeChooseFont => 'Choisir une police';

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
  String get settingsCodecFlac => 'Sans perte (FLAC) - Recommandé';

  @override
  String get settingsCodecVorbis => 'Compression maximale (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Exécute chdman verify sur les fichiers CHD nouvellement créés';

  @override
  String get settingsSameFolder => 'Même dossier que le fichier source';

  @override
  String get settingsSelectDir => 'Sélectionner un dossier...';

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
  String get settingsHasheousEnable =>
      'Activer la recherche de hachage Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifie les jeux en transmettant le SHA-1 de la ROM à hasheous.org. Désactivé par défaut ; seul le hachage de votre fichier est envoyé.';

  @override
  String get batchTitle => 'Lot terminé ! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Vous venez d\'économiser $amount';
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
      'Aucune correspondance trouvée dans les bases de données de préservation.';

  @override
  String get toolsTabCue => 'Éditeur CUE';

  @override
  String get toolsTabRenamer => 'Renommeur de ROM';

  @override
  String get toolsTab1g1r => 'Nettoyeur 1G1R';

  @override
  String get toolsTabHasher => 'Hacheur de ROM';

  @override
  String get toolsWatchTitle => 'Dossier surveillé';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcule CRC32, MD5, SHA-1 et SHA-256 en une seule passe en streaming.';

  @override
  String get toolsHasherDrop => 'Glissez une ROM ici ou cliquez pour parcourir';

  @override
  String get toolsChooseFile => 'Choisir un fichier';

  @override
  String get toolsComputeHashes => 'Calculer les hachages';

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
      'Envoie le SHA-1 du fichier à hasheous.org. Activez-le dans Paramètres → Fonctions en ligne.';

  @override
  String get toolsWatchStopped => 'Surveillance arrêtée.';

  @override
  String get toolsWatchNeedFolders =>
      'Sélectionnez d\'abord un dossier d\'entrée et un dossier de sortie.';

  @override
  String get toolsChooseFolder => 'Choisir un dossier…';

  @override
  String get toolsWatchIntro =>
      'Convertit automatiquement les ROM dès qu\'elles arrivent dans un dossier.';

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
  String get toolsClearCompleted => 'Effacer les terminés';

  @override
  String get toolsOpenCue => 'Ouvrir .cue';

  @override
  String get toolsSave => 'Enregistrer';

  @override
  String get toolsSelectMameDat => 'Sélectionner un fichier MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'Aucun DAT sélectionné';

  @override
  String get toolsSelectArcadeRomsFolder =>
      'Sélectionner le dossier des ROMs d\'arcade';

  @override
  String get toolsNoFolderSelected => 'Aucun dossier sélectionné';

  @override
  String get toolsAuditArcadeCollection => 'Auditer la collection d\'arcade';

  @override
  String get toolsArcadeIntro =>
      'Audite les ensembles de ROMs d\'arcade par rapport à un MAME XML / Logiqx DAT : vérifie les CRC des puces, les dépendances BIOS / parent et les images CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Gestionnaire Arcade / MAME';

  @override
  String get toolsAuditingCollection => 'Audit de la collection…';

  @override
  String toolsAuditFailed(String error) {
    return 'Échec de l\'audit : $error';
  }

  @override
  String get toolsSelectFolder => 'Sélectionner un dossier';

  @override
  String get toolsImportDat => 'Importer un DAT';

  @override
  String get toolsRomCollectionFolder => 'Dossier de collection de ROMs';

  @override
  String get toolsDatLibrary => 'Bibliothèque de DAT';

  @override
  String get toolsRomFolder => 'Dossier des ROMs';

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
    return 'Échec de l\'importation : $error';
  }

  @override
  String get toolsScanning => 'Analyse...';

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
    return 'Résultats : $matched correspondants · $unmatched non correspondants';
  }

  @override
  String get toolsMissingChdDisks => 'Disques CHD manquants';

  @override
  String get toolsRequiredChdImage => 'image CHD requise';

  @override
  String get settingsPerformance => 'Performances';

  @override
  String get settingsSimdMode => 'Mode SIMD (CHD Turbo)';

  @override
  String get settingsSimdModeSub =>
      'Accélérez la création et l’extraction de CHD avec une version de chdman optimisée SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'À propos du mode SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'Le mode SIMD utilise une version séparée de chdman-simd sur x86_64. Il ajoute un pipeline à triple tampon qui décompresse les prochains blocs CHD pendant que le bloc courant est haché, un hachage AVX2 et SHA-NI dispatché à l’exécution, l’inflate zlib-ng et des réglages FLAC/LZMA. La création et l’extraction de CHD sont généralement jusqu’à ~3x plus rapides, tandis que la sortie .chd reste identique octet pour octet. Les processeurs sans AVX2 ni SHA-NI utilisent automatiquement les chemins SSE2 optimisés. Sur ARM64, ou si chdman-simd n’est pas installé, OpenROM revient automatiquement au binaire chdman standard.';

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
    return 'L\'action du plugin a échoué : $error';
  }

  @override
  String get pluginTrustVerified => 'Éditeur vérifié';

  @override
  String get pluginTrustScript =>
      'Plugin de script — exécute du code sur cet appareil';

  @override
  String get pluginTrustUnverified => 'Éditeur non vérifié';

  @override
  String get pluginUiTitle => 'Plugin';

  @override
  String get pluginUiDescription =>
      'Remplissez les champs et exécutez une action.';

  @override
  String get pluginUiSelectFile => 'Sélectionner un fichier';

  @override
  String get pluginUiSelectFiles => 'Sélectionner des fichiers';

  @override
  String get pluginUiSaveFile => 'Choisir le fichier de sortie';

  @override
  String get pluginUiSelectFolder => 'Sélectionner un dossier';

  @override
  String get pluginUiOutputDir => 'Dossier de sortie';

  @override
  String get pluginUiChooseOption => 'Choisir une option';

  @override
  String get pluginUiRequired => 'Obligatoire';

  @override
  String get pluginUiRun => 'Exécuter l\'action';

  @override
  String get pluginUiNoUi => 'Ce plugin ne fournit pas d\'interface.';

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
      'Ce plugin exécute un script hors du bac à sable OpenROM. N\'exécutez que des plugins de confiance.';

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
  String get patcherArchiveRom => 'Archive — la ROM est patchée sur place';

  @override
  String get patcherBatchBuild => 'Création par lot';

  @override
  String get patcherBatchHint => 'Créer un patch par ROM modifiée';

  @override
  String get patcherBatchModified => 'ROMs modifiées';

  @override
  String get patcherBatchAddFiles => 'Ajouter des fichiers';

  @override
  String get patcherBatchEmpty => 'Aucune ROM modifiée ajoutée.';

  @override
  String get patcherBatchOutputDir => 'Dossier de sortie';

  @override
  String get patcherBatchRun => 'Créer les patches';

  @override
  String get patcherBatchResults => 'Résultats du lot';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Créés : $built • Échoués : $failed';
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
  String get presetTitle => 'Préréglage émulateur';

  @override
  String get presetNone => 'Aucun';

  @override
  String get presetNoneDesc => 'Utiliser le format choisi dans les réglages.';

  @override
  String get presetAuto => 'Auto (meilleur par console)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'PS2 disc images -> CHD in DVD mode. One file per game, fast to browse in PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'PS1 disc images -> CHD in CD mode. Multi-disc games get an M3U playlist.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'PSP ISOs -> CSO with 2048-byte blocks for PPSSPP and PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'GameCube and Wii images -> RVZ (zstd:5). Smaller than ISO with fast loading.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Best format per console, copied into EmuDeck/ES-DE folders.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Best format per console, copied into RetroDECK folders.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Best format per console, copied into Batocera folders.';

  @override
  String get deleteSourceAfterConversion =>
      'Supprimer la source après conversion';

  @override
  String get settingsDeleteSourceSub =>
      'Only after a successful integrity check.';

  @override
  String get settingsDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncTitle => 'Synchronisation portable';

  @override
  String get syncIntro =>
      'Convert and copy only the missing games to an SD card or handheld. Existing target files are skipped.';

  @override
  String get syncSourceFolder => 'Dossier source';

  @override
  String get syncTargetFolder => 'Dossier cible (carte SD)';

  @override
  String get syncFrontend => 'Arborescence';

  @override
  String get syncPreset => 'Préréglage';

  @override
  String get syncFrontendNone => 'Flat (no console folders)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Préférer les éditions RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'When duplicate titles exist, keep the edition RA recognises.';

  @override
  String get syncVerifyAfter => 'Vérifier après conversion';

  @override
  String get syncVerifyAfterSub =>
      'Checks CHD/nintool output and CSO data before finishing.';

  @override
  String get syncDeleteSource => 'Supprimer la source après synchro';

  @override
  String get syncDeleteSourceSub => 'Only after a successful integrity check.';

  @override
  String get syncDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncEstimate => 'Estimer';

  @override
  String get syncStart => 'Démarrer la synchro';

  @override
  String get syncChooseFolders => 'Choose a source folder and a target folder.';

  @override
  String get syncPlanTitle => 'Plan de synchronisation';

  @override
  String syncPlanScanned(String count) {
    return 'Files scanned: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Required: $required - Free: $free';
  }

  @override
  String get syncNotEnoughSpace => 'Espace libre insuffisant sur la cible.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Converted: $converted - Copied: $copied - Skipped: $skipped - Failed: $failed';
  }

  @override
  String get syncLastPlan => 'Last estimate';

  @override
  String get syncDeleteConfirmTitle => 'Delete source files?';

  @override
  String get syncDeleteConfirmBody =>
      'Source files are deleted only after each output passes verification. This cannot be undone.';

  @override
  String get syncDeleteConfirmAction => 'Delete sources';

  @override
  String get cancel => 'Annuler';

  @override
  String get close => 'Fermer';
}
