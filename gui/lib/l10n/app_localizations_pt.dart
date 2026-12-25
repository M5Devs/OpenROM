// ignore: unused_import
import 'package:intl/intl.dart' as intl;
import 'app_localizations.dart';

// ignore_for_file: type=lint

/// The translations for Portuguese (`pt`).
class AppLocalizationsPt extends AppLocalizations {
  AppLocalizationsPt([String locale = 'pt']) : super(locale);

  @override
  String get appTitle => 'OpenROM';

  @override
  String get appSubtitle => 'Suite universal de conversão de ROM';

  @override
  String get convertButton => 'Converter';

  @override
  String convertButtonWithCount(int count) {
    return 'Converter ($count ficheiros)';
  }

  @override
  String get dropZoneHint => 'Arraste ficheiros ROM para aqui';

  @override
  String get dropZoneSubHint => 'ou clique para procurar';

  @override
  String get settingsTitle => 'Definições de conversão';

  @override
  String get outputFormat => 'Formato de saída';

  @override
  String get compressionLevel => 'Nível de compressão';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Alto';

  @override
  String get compressionMax => 'Máximo';

  @override
  String get postProcessing => 'Pós-processamento';

  @override
  String get verifyAfterConversion => 'Verificar após a conversão';

  @override
  String get outputDestination => 'Destino de saída';

  @override
  String get browse => 'Procurar';

  @override
  String get statusWaiting => 'A aguardar...';

  @override
  String get statusConverting => 'A converter...';

  @override
  String get statusDone => 'Concluído';

  @override
  String get statusFailed => 'Falhou';

  @override
  String get settingsScreen => 'Definições';

  @override
  String get aboutScreen => 'Acerca';

  @override
  String get themeScreen => 'Temas';

  @override
  String get errorCoreNotFound =>
      'openrom-core está em falta na pasta da aplicação.';

  @override
  String get errorUnsupportedFormat =>
      'Este formato não pode ser convertido para o formato de saída selecionado.';

  @override
  String get errorDiskSpace =>
      'Espaço livre insuficiente para concluir esta conversão.';

  @override
  String get errorToolFailed =>
      'A ferramenta de conversão (chdman/maxcso) terminou de forma inesperada.';

  @override
  String get errorConversionFailed => 'A conversão parou antes de terminar.';

  @override
  String get errorFileNotFound =>
      'O ficheiro de entrada foi movido ou eliminado.';

  @override
  String get errorOutputDirNotFound =>
      'A pasta de saída selecionada já não existe.';

  @override
  String get errorPermissionDenied =>
      'O OpenROM não pode escrever na pasta de saída.';

  @override
  String get errorCorruptedFile =>
      'O ficheiro parece estar corrompido ou tem 0 bytes.';

  @override
  String get errorUnknown => 'Algo correu mal. Pode ser um erro do programa.';

  @override
  String get errorDetailsLabel => 'Detalhes';

  @override
  String get errorSandboxPermissionTitle => 'É necessária permissão do Flatpak';

  @override
  String get errorSandboxPermission =>
      'O OpenROM não consegue ler este caminho dentro da sandbox Flatpak. Conceda acesso a esta pasta no Flatseal e tente novamente.';

  @override
  String get errorSandboxPermissionActionLabel => 'Abrir Flatseal';

  @override
  String get retryButton => 'Tentar novamente';

  @override
  String get closeButton => 'Fechar';

  @override
  String get reportBugButton => 'Comunicar erro';

  @override
  String get clearQueue => 'Limpar fila';

  @override
  String get removeFile => 'Remover';

  @override
  String get openOutputFolder => 'Abrir pasta de saída';

  @override
  String get patcherTitle => 'Aplicador de patches de ROM';

  @override
  String get patcherRomFile => 'Ficheiro ROM';

  @override
  String get patcherPatchFile => 'Ficheiro de patch';

  @override
  String get patcherOutputFile => 'Ficheiro de saída';

  @override
  String get patcherSameFolder => 'Mesma pasta que a ROM';

  @override
  String get patcherIgnoreChecksum => 'Ignorar erros de soma de verificação';

  @override
  String get patcherApplyButton => 'Aplicar patch';

  @override
  String get patcherSuccess => 'Patch aplicado com sucesso!';

  @override
  String get patcherFormat => 'Formato';

  @override
  String get patcherChecksumPassed => 'aprovado';

  @override
  String get patcherChecksumSkipped => 'ignorado';

  @override
  String get patcherQueueTab => 'Fila de patches';

  @override
  String get patcherQueueAddPatch => 'Adicionar patch';

  @override
  String get patcherQueueEmpty => 'Adicione patches para os aplicar por ordem.';

  @override
  String get patcherQueueApplyButton => 'Aplicar fila';

  @override
  String patcherQueueSuccess(int count) {
    return '$count patches aplicados';
  }

  @override
  String get patcherQueueRemove => 'Remover';

  @override
  String get patcherQueueMoveUp => 'Mover para cima';

  @override
  String get patcherQueueMoveDown => 'Mover para baixo';

  @override
  String get patcherQueueOverwrite => 'Substituir a ROM de origem';

  @override
  String get patcherDropHint => 'Largue aqui os ficheiros ROM e de patch';

  @override
  String get toolsTitle => 'Ferramentas';

  @override
  String get compressorTitle => 'Compressor de ROM';

  @override
  String get compressorAddFiles => 'Adicionar ficheiros';

  @override
  String get compressorAddFolder => 'Adicionar pasta';

  @override
  String get compressorOutputFormat => 'Formato de saída';

  @override
  String get compressorLevel => 'Nível de compressão';

  @override
  String get compressorLevelFast => 'Rápido';

  @override
  String get compressorLevelNormal => 'Normal';

  @override
  String get compressorLevelUltra => 'Ultra';

  @override
  String get compressorDeleteSource => 'Eliminar origem após concluir';

  @override
  String get compressorSameFolder => 'Mesma pasta que a origem';

  @override
  String compressorButton(int count) {
    return 'Comprimir ($count ficheiros)';
  }

  @override
  String get compressorSkipped => 'Ignorado (já comprimido)';

  @override
  String get m3uTitle => 'Gerador de M3U';

  @override
  String get m3uDropHint => 'Largue aqui os ficheiros de disco';

  @override
  String get m3uOutputLabel => 'Pasta de saída';

  @override
  String get m3uButton => 'Gerar M3U';

  @override
  String m3uSuccess(String filename) {
    return 'Criado: $filename';
  }

  @override
  String get cueGeneratorTitle => 'Gerador de CUE';

  @override
  String get cueGeneratorBinFile => 'Ficheiro BIN';

  @override
  String get cueGeneratorDetectedMode => 'Modo detetado';

  @override
  String get cueGeneratorButton => 'Gerar CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Criado: $filename';
  }

  @override
  String get binMergerTitle => 'Junção de BIN';

  @override
  String get binMergerCueFile => 'Ficheiro CUE (multifaixa)';

  @override
  String binMergerDetected(int count) {
    return 'Detetados: $count ficheiros BIN';
  }

  @override
  String get binMergerButton => 'Juntar BIN';

  @override
  String binMergerSuccess(String filename) {
    return 'Juntado: $filename';
  }

  @override
  String get headerRemoverTitle => 'Remoção de cabeçalho';

  @override
  String get headerRemoverSystem => 'Sistema';

  @override
  String get headerRemoverFound => 'Cabeçalho encontrado';

  @override
  String get headerRemoverNotFound => 'Nenhum cabeçalho encontrado';

  @override
  String get headerRemoverConfidence => 'Confiança';

  @override
  String get headerRemoverBackup => 'Manter cópia de segurança (.bak)';

  @override
  String get headerRemoverButton => 'Remover cabeçalho';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM limpa: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Nenhum cabeçalho de copiadora detetado.';

  @override
  String get onlineFeaturesSection => 'Funcionalidades online';

  @override
  String get onlineFeaturesSub =>
      'Todas as funcionalidades são opcionais. Nenhum dado é recolhido sem o seu consentimento.';

  @override
  String get autoUpdateTitle => 'Verificar atualizações automaticamente';

  @override
  String get autoUpdateSub =>
      'Verifica no GitHub ao iniciar se existe uma versão mais recente';

  @override
  String get autoUpdateCheckNow => 'Verificar agora';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Está atualizado ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Atualização disponível: v$version';
  }

  @override
  String get autoUpdateDownload => 'Transferir';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle =>
      'Ativar a verificação de hash do RetroAchievements';

  @override
  String get raEnabledSub => 'Verifica se a ROM é suportada antes de carregar';

  @override
  String get raUsername => 'Nome de utilizador';

  @override
  String get raApiKey => 'Chave de API';

  @override
  String get raApiKeyHint =>
      'Obtenha a sua chave em retroachievements.org/settings';

  @override
  String get raHashChecking => 'A verificar hash...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Suportado — $title ($count conquistas)';
  }

  @override
  String get raHashNotFound => '⚠️ Não encontrado no RetroAchievements';

  @override
  String get raSaveCredentials => 'Guardar';

  @override
  String get navPatch => 'Patch';

  @override
  String get navTools => 'Ferramentas';

  @override
  String get navPlugins => 'Extensões';

  @override
  String get mediaTypeTitle => 'Tipo de suporte não reconhecido';

  @override
  String mediaTypeBody(String file) {
    return 'Tipo de suporte não reconhecido: este jogo é um CD ou um DVD?\n\nFicheiro: $file';
  }

  @override
  String get mediaCd => 'CD';

  @override
  String get mediaDvd => 'DVD';

  @override
  String get commonCancel => 'Cancelar';

  @override
  String get commonOk => 'OK';

  @override
  String get commonAdd => 'Adicionar';

  @override
  String get commonDone => 'Concluído';

  @override
  String get commonApply => 'Aplicar';

  @override
  String get commonRemove => 'Remover';

  @override
  String get commonInstall => 'Instalar';

  @override
  String get pluginsTabInstalled => 'Extensões instaladas 📦';

  @override
  String get pluginsTabStore => 'Loja de extensões 🌐🛒';

  @override
  String get pluginsTabStudio => 'Criar / Estúdio 🛠️';

  @override
  String get pluginsDropTitle => 'Largue aqui o arquivo .orplug';

  @override
  String get pluginsDropSubtitle =>
      'Instale ferramentas de ROM, extensões e formatos personalizados';

  @override
  String get pluginsBrowse => 'Procurar ficheiro .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Extensões instaladas ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Ainda não há extensões instaladas';

  @override
  String get pluginsEmptyBody =>
      'Largue um pacote .orplug acima ou explore as extensões da comunidade na loja.';

  @override
  String get pluginsUninstall => 'Desinstalar';

  @override
  String get pluginsUninstallTitle => 'Desinstalar extensão';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'Tem a certeza de que quer desinstalar \"$name\" ($id)?';
  }

  @override
  String get pluginsInstallFailed => 'Falha na instalação';

  @override
  String pluginsAlreadyInstalled(String name) {
    return '$name já está instalado';
  }

  @override
  String pluginsInstalledToast(String name) {
    return '$name instalado';
  }

  @override
  String get storeTitle => 'Mercado de extensões';

  @override
  String get storeRefresh => 'Atualizar catálogo';

  @override
  String get storeSubtitleLive =>
      'Extensões oficiais e da comunidade, servidas em direto a partir da loja.';

  @override
  String get storeSubtitleCached =>
      'A mostrar o último catálogo em cache. Restabeleça a ligação para atualizar.';

  @override
  String get storeBadgeLive => 'Em direto';

  @override
  String get storeBadgeOffline => 'Offline';

  @override
  String get storeSearchHint => 'Procurar extensões, editores, rotas…';

  @override
  String get storeAll => 'Todas';

  @override
  String get storeOfflineTitle => 'O ROMéo está offline';

  @override
  String get storeEmptyTitle => 'Ainda não há extensões publicadas';

  @override
  String get storeNoMatchTitle => 'Nenhuma extensão corresponde aos filtros';

  @override
  String get storeOfflineBody =>
      'Não foi possível contactar a loja e não existe cópia em cache. Verifique a ligação e atualize.';

  @override
  String get storeEmptyBody =>
      'Volte em breve — surgem novas extensões com frequência.';

  @override
  String get storeNoMatchBody =>
      'Experimente outro termo de pesquisa ou categoria.';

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
  String get deepLinkTitle => 'Instalar a extensão a partir da ligação?';

  @override
  String get deepLinkBody =>
      'Uma ligação openrom:// quer instalar uma extensão. Reveja-a antes de continuar.';

  @override
  String get deepLinkPlugin => 'Extensão';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Versão';

  @override
  String get deepLinkPublisher => 'Editor';

  @override
  String get deepLinkCategory => 'Categoria';

  @override
  String get deepLinkRequiresCore => 'Requer núcleo';

  @override
  String get deepLinkVerified =>
      'A transferência é verificada com o SHA-256 publicado antes da instalação.';

  @override
  String get deepLinkNotFoundTitle => 'Extensão não encontrada';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Não foi encontrada nenhuma extensão com o ID \"$id\" no catálogo da loja.';
  }

  @override
  String get studioTitle => 'Estúdio visual de criação .orplug';

  @override
  String get studioIntro =>
      'Crie uma nova extensão ou abra uma pasta de projeto existente.';

  @override
  String get studioNew => 'Novo';

  @override
  String get studioOpen => 'Abrir';

  @override
  String get studioRescan => 'Reanalisar projeto';

  @override
  String get studioIdentity => 'Identidade';

  @override
  String get studioPluginId => 'ID da extensão';

  @override
  String get studioDisplayName => 'Nome apresentado';

  @override
  String get studioVersion => 'Versão (SemVer)';

  @override
  String get studioMinCore => 'Versão mínima do núcleo';

  @override
  String get studioCategory => 'Categoria';

  @override
  String get studioPublisher => 'Editor';

  @override
  String get studioPublisherId => 'ID do editor';

  @override
  String get studioPublisherName => 'Nome do editor';

  @override
  String get studioVerified => 'Verificado';

  @override
  String get studioVerifiedTip =>
      'Os editores verificados recebem o visto azul na loja';

  @override
  String get studioDescriptionRoutes => 'Descrição e rotas';

  @override
  String get studioDescription => 'Descrição';

  @override
  String get studioRouteHint => 'Adicionar rota (ex. ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Ainda não há rotas.';

  @override
  String get studioBinaries => 'Binários';

  @override
  String get studioBinariesHelp =>
      'Anexe um executável por plataforma. Os hashes SHA-256 são calculados automaticamente ao guardar ou compilar.';

  @override
  String get studioNotSet => 'não definido';

  @override
  String get studioReplace => 'Substituir';

  @override
  String get studioExecutionArgs => 'Argumentos de execução';

  @override
  String get studioPlaceholders =>
      'Marcadores: bin (executável) · in (entrada) · out (saída) · outdir (pasta de saída) · cue (folha CUE)';

  @override
  String get studioArgsTemplate => 'Modelo de argumentos';

  @override
  String get studioBuild => 'Compilar';

  @override
  String get studioSaveManifest => 'Guardar manifesto';

  @override
  String get studioValidate => 'Validar';

  @override
  String get studioBuildPackage => 'Compilar .orplug';

  @override
  String studioLastBuild(String path, String sha) {
    return 'Última compilação: $path · sha256 $sha';
  }

  @override
  String get studioCopyMarketplace => 'Copiar JSON do mercado';

  @override
  String get studioMarketplaceCopied => 'JSON do mercado copiado';

  @override
  String get studioManifestValid => 'O manifesto é válido';

  @override
  String get studioValidationIssues => 'Problemas de validação';

  @override
  String get studioBuiltTitle => '.orplug compilado';

  @override
  String get studioArchive => 'Arquivo';

  @override
  String get studioSize => 'Tamanho';

  @override
  String studioSizeBytes(int bytes) {
    return '$bytes bytes';
  }

  @override
  String get studioMarketplaceEntry =>
      'Entrada do mercado (cole no catálogo da loja):';

  @override
  String get studioCopyJson => 'Copiar JSON';

  @override
  String get studioNewProjectTitle => 'Escolha onde criar a extensão';

  @override
  String get studioOpenProjectTitle =>
      'Escolha uma pasta de projeto da extensão';

  @override
  String get studioDefaultName => 'A minha ferramenta';

  @override
  String get themeEditorTitle => 'Editor de temas';

  @override
  String get themeThemeName => 'Nome do tema';

  @override
  String get themePickWallpaper => 'Escolha um fundo (GIF, PNG, JPG ou WebP)';

  @override
  String get themePickDropzone =>
      'Escolha uma ilustração para a área de largar (GIF ou PNG)';

  @override
  String get themePickFont =>
      'Escolha um tipo de letra para a interface (TTF ou OTF)';

  @override
  String get themeImportSkinBundle => 'Importar pacote .orskin';

  @override
  String get themeExportSkinBundle => 'Exportar pacote .orskin';

  @override
  String get themeImportShort => 'Importar .orskin';

  @override
  String get themeExportShort => 'Exportar .orskin';

  @override
  String themeImportFailed(String error) {
    return 'Falha na importação: $error';
  }

  @override
  String themeExportFailed(String error) {
    return 'Falha na exportação: $error';
  }

  @override
  String themeImported(String name) {
    return 'Tema \"$name\" importado';
  }

  @override
  String themeExported(String path) {
    return 'Exportado para $path';
  }

  @override
  String get themePickColor => 'Escolher cor';

  @override
  String get themeHue => 'Matiz';

  @override
  String get themeSaturation => 'Saturação';

  @override
  String get themeValue => 'Brilho';

  @override
  String get themeColors => 'Cores';

  @override
  String get themeBackground => 'Fundo';

  @override
  String get themeSurface => 'Superfície';

  @override
  String get themeAccent => 'Destaque';

  @override
  String get themeTextPrimary => 'Texto principal';

  @override
  String get themeTextSecondary => 'Texto secundário';

  @override
  String get themeSidebarBg => 'Fundo da barra lateral';

  @override
  String get themeCardBg => 'Fundo dos cartões';

  @override
  String get themeTerminalBg => 'Fundo do terminal';

  @override
  String get themeTerminalText => 'Texto do terminal';

  @override
  String get themeGeometry => 'Geometria do tema e fundo';

  @override
  String get themeCornerRadius => 'Raio dos cantos';

  @override
  String get themeWallpaperOpacity => 'Opacidade do fundo';

  @override
  String get themeWallpaperBlur => 'Desfoque do fundo';

  @override
  String get themeChooseWallpaper => 'Escolher fundo';

  @override
  String get themeChooseDropzone => 'Escolher área de largar';

  @override
  String get themeChooseFont => 'Escolher tipo de letra';

  @override
  String get themeSidebarTabs => 'Separadores da barra lateral';

  @override
  String get themeSidebarTabsHelp =>
      'Desmarque um separador para o ocultar da barra lateral e da navegação.';

  @override
  String get themeSaveTheme => 'Guardar tema';

  @override
  String get themeLivePreview => 'Pré-visualização em direto';

  @override
  String get settingsLanguage => 'Idioma';

  @override
  String get settingsAudioCodec => 'Codec de áudio de CD (CHD)';

  @override
  String get settingsCodecFlac => 'Sem perdas (FLAC) – recomendado';

  @override
  String get settingsCodecVorbis => 'Compressão máxima (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Executa chdman verify nos ficheiros CHD recentemente criados';

  @override
  String get settingsSameFolder => 'Mesma pasta que o ficheiro de origem';

  @override
  String get settingsSelectDir => 'Selecionar pasta...';

  @override
  String get settingsThemeSystem => 'Sistema';

  @override
  String get settingsThemeLight => 'Claro';

  @override
  String get settingsThemeDark => 'Escuro';

  @override
  String get settingsUpdateError => 'Erro ao verificar atualizações';

  @override
  String get settingsRaSaved => 'Credenciais do RetroAchievements guardadas';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Ativar a pesquisa de hash do Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifica jogos enviando o SHA-1 da ROM para hasheous.org. Desativado por predefinição; apenas o hash do ficheiro é enviado.';

  @override
  String get batchTitle => 'Lote concluído! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Poupança de $amount';
  }

  @override
  String batchSavedDetail(String percent, int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'jogos',
      one: 'jogo',
    );
    return '(redução de $percent) em $count $_temp0!';
  }

  @override
  String batchAllProcessed(int count) {
    String _temp0 = intl.Intl.pluralLogic(
      count,
      locale: localeName,
      other: 'ficheiros',
      one: 'ficheiro',
    );
    return 'Os $count $_temp0 foram processados com sucesso!';
  }

  @override
  String get batchAwesome => 'Fantástico!';

  @override
  String get hasheousUnknown => 'Título desconhecido';

  @override
  String hasheousMore(int count) {
    return '+ $count mais';
  }

  @override
  String hasheousVerifiedIn(String source) {
    return 'Verificado em $source';
  }

  @override
  String get hasheousNoMatch =>
      'Nenhuma correspondência nas bases de dados de preservação.';

  @override
  String get toolsTabCue => 'Editor CUE';

  @override
  String get toolsTabRenamer => 'Renomeador de ROM';

  @override
  String get toolsTab1g1r => 'Limpador 1G1R';

  @override
  String get toolsTabHasher => 'Ferramenta de hash de ROM';

  @override
  String get toolsWatchTitle => 'Pasta vigiada';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcula CRC32, MD5, SHA-1 e SHA-256 numa única passagem contínua.';

  @override
  String get toolsHasherDrop =>
      'Arraste uma ROM para aqui ou clique para procurar';

  @override
  String get toolsChooseFile => 'Escolher ficheiro';

  @override
  String get toolsComputeHashes => 'Calcular hashes';

  @override
  String get toolsResults => 'Resultados';

  @override
  String get toolsCopyAll => 'Copiar tudo';

  @override
  String get toolsFileSize => 'Tamanho do ficheiro';

  @override
  String get toolsIdentifying => 'A identificar…';

  @override
  String get toolsIdentifyGame => 'Identificar jogo (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Envia o SHA-1 do ficheiro para hasheous.org. Ative em Definições → Funcionalidades online.';

  @override
  String get toolsWatchStopped => 'Vigilância parada.';

  @override
  String get toolsWatchNeedFolders =>
      'Selecione primeiro uma pasta de entrada e uma de saída.';

  @override
  String get toolsChooseFolder => 'Escolher pasta…';

  @override
  String get toolsWatchIntro =>
      'Converta ROM automaticamente à medida que chegam a uma pasta.';

  @override
  String get toolsInputFolder => 'Pasta de entrada';

  @override
  String get toolsOutputFolder => 'Pasta de saída';

  @override
  String get toolsTargetFormat => 'Formato de destino';

  @override
  String get toolsDeleteSource => 'Eliminar origem após a conversão';

  @override
  String get toolsStopWatching => 'Parar vigilância';

  @override
  String get toolsStartWatching => 'Iniciar vigilância';

  @override
  String get toolsActive => 'Ativo';

  @override
  String get toolsLiveLog => 'Registo em direto';

  @override
  String get toolsNoActivity => 'Ainda não há atividade.';

  @override
  String themeSaved(String name) {
    return 'Tema \"$name\" guardado!';
  }

  @override
  String get toolsClearCompleted => 'Limpar concluídos';

  @override
  String get toolsOpenCue => 'Abrir .cue';

  @override
  String get toolsSave => 'Guardar';

  @override
  String get toolsSelectMameDat => 'Selecionar ficheiro MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'Nenhum DAT selecionado';

  @override
  String get toolsSelectArcadeRomsFolder => 'Selecionar pasta de ROM de arcade';

  @override
  String get toolsNoFolderSelected => 'Nenhuma pasta selecionada';

  @override
  String get toolsAuditArcadeCollection => 'Auditar coleção de arcade';

  @override
  String get toolsArcadeIntro =>
      'Audita conjuntos de ROM de arcade com MAME XML / Logiqx DAT — verifica os CRC dos chips, as dependências de BIOS/pai e as imagens CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Gestor de arcade / MAME';

  @override
  String get toolsAuditingCollection => 'A auditar coleção…';

  @override
  String toolsAuditFailed(String error) {
    return 'Falha na auditoria: $error';
  }

  @override
  String get toolsSelectFolder => 'Selecionar pasta';

  @override
  String get toolsImportDat => 'Importar DAT';

  @override
  String get toolsRomCollectionFolder => 'Pasta da coleção de ROM';

  @override
  String get toolsDatLibrary => 'Biblioteca DAT';

  @override
  String get toolsRomFolder => 'Pasta ROM';

  @override
  String get toolsScan => 'Analisar';

  @override
  String get toolsDryRun => 'Simulação';

  @override
  String get toolsDryRunPreview => 'Simulação / Pré-visualização';

  @override
  String get toolsNoDatsImported =>
      'Ainda não foram importados DAT. Importe um ficheiro DAT No-Intro ou Redump.';

  @override
  String get toolsRegionPriorityOrder => 'Ordem de prioridade de regiões';

  @override
  String get toolsDatImported => 'DAT importado com sucesso';

  @override
  String toolsImportFailed(String error) {
    return 'Falha na importação: $error';
  }

  @override
  String get toolsScanning => 'A analisar...';

  @override
  String toolsScanFailed(String error) {
    return 'Falha na análise: $error';
  }

  @override
  String get toolsSimulating => 'A simular...';

  @override
  String get toolsRenaming => 'A renomear...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count ficheiros seriam renomeados (simulação)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count ficheiros renomeados com sucesso';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Falha ao renomear: $error';
  }

  @override
  String get toolsPreviewRename => 'Pré-visualizar renomeação';

  @override
  String get toolsRename => 'Renomear';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Resultados: $matched correspondidos · $unmatched sem correspondência';
  }

  @override
  String get toolsMissingChdDisks => 'Discos CHD em falta';

  @override
  String get toolsRequiredChdImage => 'imagem CHD necessária';

  @override
  String get settingsPerformance => 'Desempenho';

  @override
  String get settingsSimdMode => 'Modo SIMD (Turbo CHD)';

  @override
  String get settingsSimdModeSub =>
      'Acelere a criação e extração de CHD com uma compilação de chdman otimizada para SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'Acerca do modo SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'O modo SIMD usa uma compilação chdman-simd separada em x86_64. Adiciona um pipeline de triplo buffer que descomprime os blocos CHD seguintes enquanto calcula o hash do atual, hashing AVX2 e SHA-NI despachado em runtime, inflate zlib-ng e afinação FLAC/LZMA. A criação e extração de CHD são normalmente até ~3x mais rápidas, enquanto a saída .chd permanece idêntica byte a byte. CPUs sem AVX2 ou SHA-NI usam automaticamente caminhos SSE2 otimizados. Em ARM64, ou se o chdman-simd não estiver instalado, o OpenROM recorre automaticamente ao chdman padrão.';

  @override
  String get pluginRunAction => 'Executar';

  @override
  String get pluginRunning => 'A executar...';

  @override
  String pluginRunSuccess(String name) {
    return '$name concluído com sucesso';
  }

  @override
  String pluginRunFailed(String error) {
    return 'Falha na ação da extensão: $error';
  }

  @override
  String get pluginTrustVerified => 'Editor verificado';

  @override
  String get pluginTrustScript =>
      'Extensão de script — executa código neste dispositivo';

  @override
  String get pluginTrustUnverified => 'Editor não verificado';

  @override
  String get pluginUiTitle => 'Extensão';

  @override
  String get pluginUiDescription => 'Preencha os campos e execute uma ação.';

  @override
  String get pluginUiSelectFile => 'Escolher ficheiro';

  @override
  String get pluginUiSelectFiles => 'Escolher ficheiros';

  @override
  String get pluginUiSaveFile => 'Escolher ficheiro de saída';

  @override
  String get pluginUiSelectFolder => 'Selecionar pasta';

  @override
  String get pluginUiOutputDir => 'Pasta de saída';

  @override
  String get pluginUiChooseOption => 'Escolha uma opção';

  @override
  String get pluginUiRequired => 'Obrigatório';

  @override
  String get pluginUiRun => 'Executar ação';

  @override
  String get pluginUiNoUi => 'Esta extensão não fornece interface.';

  @override
  String get pluginUiRequiredFields =>
      'Preencha primeiro os campos obrigatórios.';

  @override
  String get pluginUiLog => 'Saída';

  @override
  String pluginUiExitCode(int code) {
    return 'Código de saída: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Esta extensão executa um script fora da sandbox do OpenROM. Execute apenas extensões de confiança.';

  @override
  String pluginUiUnsupported(String type) {
    return 'Elemento de interface não suportado: $type';
  }

  @override
  String get patcherOutputNaming => 'Nome de saída';

  @override
  String get patcherNamingSuffix => 'Sufixo (_patched)';

  @override
  String get patcherNamingPatched => '(patched)';

  @override
  String get patcherNamingPatch => 'Nome do ficheiro de patch';

  @override
  String get patcherArchiveRom => 'Arquivar — a ROM é modificada no local';

  @override
  String get patcherBatchBuild => 'Compilação em lote';

  @override
  String get patcherBatchHint => 'Crie um patch por cada ROM modificada';

  @override
  String get patcherBatchModified => 'ROM modificadas';

  @override
  String get patcherBatchAddFiles => 'Adicionar ficheiros';

  @override
  String get patcherBatchEmpty =>
      'Ainda não foram adicionadas ROM modificadas.';

  @override
  String get patcherBatchOutputDir => 'Pasta de saída';

  @override
  String get patcherBatchRun => 'Compilar patches';

  @override
  String get patcherBatchResults => 'Resultados do lote';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Compilados: $built • Falhados: $failed';
  }

  @override
  String get patcherAutoDetected => 'detetado automaticamente';

  @override
  String get patcherSspWarning =>
      'Os patches SSP modificam diretamente o ficheiro BIN. Cria uma cópia de segurança antes de aplicar!';

  @override
  String get patcherOriginalRom => 'ROM original (origem)';

  @override
  String get patcherModifiedRom => 'ROM modificada (destino)';

  @override
  String get patcherOutputPatchFile => 'Ficheiro de patch de saída';

  @override
  String get patcherCreateButton => 'Criar patch';

  @override
  String get patcherBuildTab => 'Compilar patch';

  @override
  String get patcherBuildSuccess => 'Patch criado com sucesso!';

  @override
  String get patcherSelectOutputFile => 'Selecionar ficheiro de saída';

  @override
  String get patcherSelectPatchOutputFile =>
      'Selecionar ficheiro de patch de saída';

  @override
  String get presetTitle => 'Predefinição de emulador';

  @override
  String get presetNone => 'Nenhuma';

  @override
  String get presetNoneDesc => 'Use o formato selecionado nas definições.';

  @override
  String get presetAuto => 'Automático (o melhor por consola)';

  @override
  String get presetPcsx2 => 'PCSX2 (PS2)';

  @override
  String get presetPcsx2Desc =>
      'Imagens de disco PS2 -> CHD em modo DVD. Um ficheiro por jogo, rápido de explorar no PCSX2.';

  @override
  String get presetDuckstation => 'DuckStation (PS1)';

  @override
  String get presetDuckstationDesc =>
      'Imagens de disco PS1 -> CHD em modo CD. Os jogos multi-disco recebem uma lista M3U.';

  @override
  String get presetPpsspp => 'PPSSPP / Adrenaline (PSP)';

  @override
  String get presetPpssppDesc =>
      'ISOs PSP -> CSO com blocos de 2048 bytes para PPSSPP e PS Vita Adrenaline.';

  @override
  String get presetDolphin => 'Dolphin (GameCube / Wii)';

  @override
  String get presetDolphinDesc =>
      'Imagens GameCube e Wii -> RVZ (zstd:5). Mais pequenas que o ISO e com carregamento rápido.';

  @override
  String get presetEmudeck => 'EmuDeck';

  @override
  String get presetEmudeckDesc =>
      'Melhor formato por consola, copiado para as pastas EmuDeck/ES-DE.';

  @override
  String get presetRetrodeck => 'RetroDECK';

  @override
  String get presetRetrodeckDesc =>
      'Melhor formato por consola, copiado para as pastas RetroDECK.';

  @override
  String get presetBatocera => 'Batocera';

  @override
  String get presetBatoceraDesc =>
      'Melhor formato por consola, copiado para as pastas Batocera.';

  @override
  String get deleteSourceAfterConversion => 'Eliminar origem após a conversão';

  @override
  String get settingsDeleteSourceSub =>
      'Apenas após uma verificação de integridade bem-sucedida.';

  @override
  String get settingsDeleteSourceWarning =>
      'Aviso: os ficheiros de origem são eliminados permanentemente. Mantenha cópias de segurança.';

  @override
  String get syncTitle => 'Sincronização com consola portátil';

  @override
  String get syncIntro =>
      'Converta e copie apenas os jogos em falta para um cartão SD ou consola portátil. Os ficheiros de destino existentes são ignorados.';

  @override
  String get syncSourceFolder => 'Pasta de origem';

  @override
  String get syncTargetFolder => 'Pasta de destino (cartão SD)';

  @override
  String get syncFrontend => 'Estrutura de pastas';

  @override
  String get syncPreset => 'Predefinição';

  @override
  String get syncFrontendNone => 'Plana (sem pastas por consola)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Preferir edições RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'Quando existirem títulos duplicados, mantenha a edição reconhecida pelo RA.';

  @override
  String get syncVerifyAfter => 'Verificar após a conversão';

  @override
  String get syncVerifyAfterSub =>
      'Verifica a saída CHD/nintool e os dados CSO antes de terminar.';

  @override
  String get syncDeleteSource => 'Eliminar origem após sincronização';

  @override
  String get syncDeleteSourceSub =>
      'Apenas após uma verificação de integridade bem-sucedida.';

  @override
  String get syncDeleteSourceWarning =>
      'Aviso: os ficheiros de origem são eliminados permanentemente. Mantenha cópias de segurança.';

  @override
  String get syncEstimate => 'Estimar';

  @override
  String get syncStart => 'Iniciar sincronização';

  @override
  String get syncChooseFolders =>
      'Escolha uma pasta de origem e uma pasta de destino.';

  @override
  String get syncPlanTitle => 'Plano de sincronização';

  @override
  String syncPlanScanned(String count) {
    return 'Ficheiros analisados: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Necessário: $required - Livre: $free';
  }

  @override
  String get syncNotEnoughSpace => 'Espaço livre insuficiente no destino.';

  @override
  String syncPlanResult(
      String converted, String copied, String skipped, String failed) {
    return 'Convertidos: $converted - Copiados: $copied - Ignorados: $skipped - Falhados: $failed';
  }

  @override
  String get syncLastPlan => 'Última estimativa';

  @override
  String get syncDeleteConfirmTitle => 'Eliminar os ficheiros de origem?';

  @override
  String get syncDeleteConfirmBody =>
      'Os ficheiros de origem só são eliminados depois de cada saída passar a verificação. Isto não pode ser anulado.';

  @override
  String get syncDeleteConfirmAction => 'Eliminar origens';

  @override
  String get cancel => 'Cancelar';

  @override
  String get close => 'Fechar';
}
