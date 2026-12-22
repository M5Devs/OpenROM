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
  String get appSubtitle => 'Suíte Universal de Conversão de ROMs';

  @override
  String get convertButton => 'Converter';

  @override
  String convertButtonWithCount(int count) {
    return 'Converter ($count Arquivos)';
  }

  @override
  String get dropZoneHint => 'Arraste e solte arquivos ROM aqui';

  @override
  String get dropZoneSubHint => 'ou Clique para navegar';

  @override
  String get settingsTitle => 'Configurações de Conversão';

  @override
  String get outputFormat => 'Formato de Saída';

  @override
  String get compressionLevel => 'Nível de Compressão';

  @override
  String get compressionNormal => 'Normal';

  @override
  String get compressionHigh => 'Alta';

  @override
  String get compressionMax => 'Máxima';

  @override
  String get postProcessing => 'Pós-Processamento';

  @override
  String get verifyAfterConversion => 'Verificar após a conversão';

  @override
  String get outputDestination => 'Destino de Saída';

  @override
  String get browse => 'Navegar';

  @override
  String get statusWaiting => 'Aguardando...';

  @override
  String get statusConverting => 'Convertendo...';

  @override
  String get statusDone => 'Concluído';

  @override
  String get statusFailed => 'Falhou';

  @override
  String get settingsScreen => 'Configurações';

  @override
  String get aboutScreen => 'Sobre';

  @override
  String get themeScreen => 'Temas';

  @override
  String get errorCoreNotFound =>
      'openrom-core não encontrado. Por favor, baixe o ZIP completo novamente.';

  @override
  String get errorUnsupportedFormat =>
      'Este formato de arquivo não é suportado.';

  @override
  String get errorDiskSpace =>
      'Espaço em disco insuficiente para esta conversão.';

  @override
  String get errorToolFailed =>
      'A ferramenta de conversão (chdman/maxcso) fechou inesperadamente.';

  @override
  String get errorConversionFailed =>
      'A conversão falhou. O arquivo ROM pode estar corrompido.';

  @override
  String get errorFileNotFound =>
      'O arquivo de entrada foi movido ou removido.';

  @override
  String get errorOutputDirNotFound =>
      'A pasta de saída selecionada não existe mais.';

  @override
  String get errorPermissionDenied =>
      'O OpenROM não tem permissão para escrever na pasta de saída.';

  @override
  String get errorCorruptedFile =>
      'O arquivo parece estar corrompido ou tem 0 bytes.';

  @override
  String get errorUnknown => 'Ocorreu um erro inesperado.';

  @override
  String get errorDetailsLabel => 'Detalhes';

  @override
  String get errorSandboxPermissionTitle => 'Permissão do Flatpak necessária';

  @override
  String get errorSandboxPermission =>
      'O OpenROM não consegue ler este caminho dentro do sandbox do Flatpak. Conceda acesso a esta pasta no Flatseal e tente novamente.';

  @override
  String get errorSandboxPermissionActionLabel => 'Abrir Flatseal';

  @override
  String get retryButton => 'Tentar novamente';

  @override
  String get closeButton => 'Fechar';

  @override
  String get reportBugButton => 'Reportar Erro';

  @override
  String get clearQueue => 'Limpar Fila';

  @override
  String get removeFile => 'Remover';

  @override
  String get openOutputFolder => 'Abrir Pasta de Saída';

  @override
  String get patcherTitle => 'Aplicador de correções';

  @override
  String get patcherRomFile => 'Arquivo ROM';

  @override
  String get patcherPatchFile => 'Arquivo de correção';

  @override
  String get patcherOutputFile => 'Arquivo de Saída';

  @override
  String get patcherSameFolder => 'Mesma pasta do ROM';

  @override
  String get patcherIgnoreChecksum => 'Ignorar erros de verificação';

  @override
  String get patcherApplyButton => 'Aplicar correção';

  @override
  String get patcherSuccess => 'Correção aplicada com sucesso!';

  @override
  String get patcherFormat => 'Formato';

  @override
  String get patcherChecksumPassed => 'passou';

  @override
  String get patcherChecksumSkipped => 'ignorado';

  @override
  String get patcherQueueTab => 'Fila de patches';

  @override
  String get patcherQueueAddPatch => 'Adicionar patch';

  @override
  String get patcherQueueEmpty => 'Adicione patches para aplicá-los em ordem.';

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
  String get patcherQueueOverwrite => 'Sobrescrever a ROM de origem';

  @override
  String get patcherDropHint => 'Arraste e solte os arquivos ROM e Patch aqui';

  @override
  String get toolsTitle => 'Ferramentas';

  @override
  String get compressorTitle => 'Compressor de ROM';

  @override
  String get compressorAddFiles => 'Adicionar arquivos';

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
  String get compressorDeleteSource => 'Excluir origem ao concluir';

  @override
  String get compressorSameFolder => 'Mesma pasta de origem';

  @override
  String compressorButton(int count) {
    return 'Comprimir ($count arquivos)';
  }

  @override
  String get compressorSkipped => 'Ignorado (já comprimido)';

  @override
  String get m3uTitle => 'Gerador M3U';

  @override
  String get m3uDropHint => 'Solte os arquivos de disco aqui';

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
  String get cueGeneratorBinFile => 'Arquivo BIN';

  @override
  String get cueGeneratorDetectedMode => 'Modo detectado';

  @override
  String get cueGeneratorButton => 'Gerar CUE';

  @override
  String cueGeneratorSuccess(String filename) {
    return 'Criado: $filename';
  }

  @override
  String get binMergerTitle => 'Unificador de BIN';

  @override
  String get binMergerCueFile => 'Arquivo CUE (multifaixa)';

  @override
  String binMergerDetected(int count) {
    return 'Detectado: $count arquivos BIN';
  }

  @override
  String get binMergerButton => 'Unir BINs';

  @override
  String binMergerSuccess(String filename) {
    return 'Unido: $filename';
  }

  @override
  String get headerRemoverTitle => 'Removedor de Cabeçalho';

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
  String get headerRemoverButton => 'Remover Cabeçalho';

  @override
  String headerRemoverSuccess(String filename) {
    return 'ROM limpa: $filename';
  }

  @override
  String get headerRemoverNoHeader => 'Nenhum cabeçalho de copiador detectado.';

  @override
  String get onlineFeaturesSection => 'Recursos online';

  @override
  String get onlineFeaturesSub =>
      'Todos os recursos são opcionais. Nenhum dado é coletado sem o seu consentimento.';

  @override
  String get autoUpdateTitle => 'Verificar atualizações automaticamente';

  @override
  String get autoUpdateSub =>
      'Verifica o GitHub na inicialização para uma versão mais recente';

  @override
  String get autoUpdateCheckNow => 'Verificar agora';

  @override
  String autoUpdateUpToDate(String version) {
    return 'Você está atualizado ($version)';
  }

  @override
  String autoUpdateAvailable(String version) {
    return 'Atualização disponível: v$version';
  }

  @override
  String get autoUpdateDownload => 'Baixar';

  @override
  String get raSection => 'RetroAchievements';

  @override
  String get raEnabledTitle =>
      'Ativar verificação de hash do RetroAchievements';

  @override
  String get raEnabledSub =>
      'Verifica se a sua ROM é suportada antes de carregar';

  @override
  String get raUsername => 'Nome de usuário';

  @override
  String get raApiKey => 'Chave de API';

  @override
  String get raApiKeyHint =>
      'Obtenha sua chave em retroachievements.org/settings';

  @override
  String get raHashChecking => 'Verificando hash...';

  @override
  String raHashFound(String title, int count) {
    return '✅ Suportado — $title ($count conquistas)';
  }

  @override
  String get raHashNotFound => '⚠️ Não encontrado no RetroAchievements';

  @override
  String get raSaveCredentials => 'Salvar';

  @override
  String get navPatch => 'Patch';

  @override
  String get navTools => 'Ferramentas';

  @override
  String get navPlugins => 'Plugins';

  @override
  String get mediaTypeTitle => 'Tipo de mídia não reconhecido';

  @override
  String mediaTypeBody(String file) {
    return 'Tipo de mídia não reconhecido: este jogo é um CD ou um DVD?\n\nArquivo: $file';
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
  String get pluginsTabInstalled => 'Plugins instalados 📦';

  @override
  String get pluginsTabStore => 'Loja de plugins 🌐🛒';

  @override
  String get pluginsTabStudio => 'Criar / Estúdio 🛠️';

  @override
  String get pluginsDropTitle => 'Arraste e solte um arquivo .orplug aqui';

  @override
  String get pluginsDropSubtitle =>
      'Instale ferramentas, extensões e formatos de ROM personalizados';

  @override
  String get pluginsBrowse => 'Procurar arquivo .orplug';

  @override
  String pluginsInstalledHeading(int count) {
    return 'Plugins instalados ($count)';
  }

  @override
  String get pluginsEmptyTitle => 'Nenhum plugin instalado ainda';

  @override
  String get pluginsEmptyBody =>
      'Solte um pacote .orplug acima ou explore os plugins da comunidade na Loja.';

  @override
  String get pluginsUninstall => 'Desinstalar';

  @override
  String get pluginsUninstallTitle => 'Desinstalar plugin';

  @override
  String pluginsUninstallBody(String name, String id) {
    return 'Tem certeza de que deseja desinstalar \"$name\" ($id)?';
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
  String get storeTitle => 'Mercado de plugins';

  @override
  String get storeRefresh => 'Atualizar catálogo';

  @override
  String get storeSubtitleLive =>
      'Plugins oficiais e da comunidade, servidos ao vivo pela loja.';

  @override
  String get storeSubtitleCached =>
      'Exibindo o último catálogo em cache. Reconecte-se para atualizar.';

  @override
  String get storeBadgeLive => 'Ao vivo';

  @override
  String get storeBadgeOffline => 'Offline';

  @override
  String get storeSearchHint => 'Pesquisar plugins, publicadores, rotas…';

  @override
  String get storeAll => 'Todos';

  @override
  String get storeOfflineTitle => 'O ROMéo está offline';

  @override
  String get storeEmptyTitle => 'Nenhum plugin publicado ainda';

  @override
  String get storeNoMatchTitle => 'Nenhum plugin corresponde aos seus filtros';

  @override
  String get storeOfflineBody =>
      'Não foi possível acessar a loja e não há cópia em cache. Verifique sua conexão e atualize.';

  @override
  String get storeEmptyBody =>
      'Volte em breve — novos plugins chegam com frequência.';

  @override
  String get storeNoMatchBody => 'Tente outro termo de pesquisa ou categoria.';

  @override
  String get storeVerifiedPublisher => 'Publicador verificado';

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
  String get deepLinkTitle => 'Instalar plugin pelo link?';

  @override
  String get deepLinkBody =>
      'Um link openrom:// deseja instalar um plugin. Revise-o antes de continuar.';

  @override
  String get deepLinkPlugin => 'Plugin';

  @override
  String get deepLinkId => 'ID';

  @override
  String get deepLinkVersion => 'Versão';

  @override
  String get deepLinkPublisher => 'Publicador';

  @override
  String get deepLinkCategory => 'Categoria';

  @override
  String get deepLinkRequiresCore => 'Requer núcleo';

  @override
  String get deepLinkVerified =>
      'O download é verificado em relação ao SHA-256 publicado antes da instalação.';

  @override
  String get deepLinkNotFoundTitle => 'Plugin não encontrado';

  @override
  String deepLinkNotFoundBody(String id) {
    return 'Nenhum plugin com o ID \"$id\" foi encontrado no catálogo da loja.';
  }

  @override
  String get studioTitle => 'Estúdio visual de criação de .orplug';

  @override
  String get studioIntro =>
      'Crie um novo plugin ou abra uma pasta de projeto existente.';

  @override
  String get studioNew => 'Novo';

  @override
  String get studioOpen => 'Abrir';

  @override
  String get studioRescan => 'Reexaminar projeto';

  @override
  String get studioIdentity => 'Identidade';

  @override
  String get studioPluginId => 'ID do plugin';

  @override
  String get studioDisplayName => 'Nome de exibição';

  @override
  String get studioVersion => 'Versão (SemVer)';

  @override
  String get studioMinCore => 'Versão mínima do núcleo';

  @override
  String get studioCategory => 'Categoria';

  @override
  String get studioPublisher => 'Publicador';

  @override
  String get studioPublisherId => 'ID do publicador';

  @override
  String get studioPublisherName => 'Nome do publicador';

  @override
  String get studioVerified => 'Verificado';

  @override
  String get studioVerifiedTip =>
      'Publicadores verificados recebem o selo azul na loja';

  @override
  String get studioDescriptionRoutes => 'Descrição e rotas';

  @override
  String get studioDescription => 'Descrição';

  @override
  String get studioRouteHint => 'Adicionar rota (ex.: ISO -> WUA)';

  @override
  String get studioNoRoutes => 'Nenhuma rota ainda.';

  @override
  String get studioBinaries => 'Binários';

  @override
  String get studioBinariesHelp =>
      'Anexe um executável por plataforma. Os hashes SHA-256 são calculados automaticamente ao salvar ou compilar.';

  @override
  String get studioNotSet => 'não definido';

  @override
  String get studioReplace => 'Substituir';

  @override
  String get studioExecutionArgs => 'Argumentos de execução';

  @override
  String get studioPlaceholders =>
      'Espaços reservados: bin (executável) · in (entrada) · out (saída) · outdir (pasta de saída) · cue (folha CUE)';

  @override
  String get studioArgsTemplate => 'Modelo de argumentos';

  @override
  String get studioBuild => 'Compilar';

  @override
  String get studioSaveManifest => 'Salvar manifesto';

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
  String get studioNewProjectTitle => 'Selecione onde criar o plugin';

  @override
  String get studioOpenProjectTitle =>
      'Selecione uma pasta de projeto de plugin';

  @override
  String get studioDefaultName => 'Minha ferramenta';

  @override
  String get themeEditorTitle => 'Editor de tema';

  @override
  String get themeThemeName => 'Nome do tema';

  @override
  String get themePickWallpaper =>
      'Escolha um papel de parede (GIF, PNG, JPG ou WebP)';

  @override
  String get themePickDropzone =>
      'Escolha uma ilustração de área de soltar (GIF ou PNG)';

  @override
  String get themePickFont => 'Escolha uma fonte da interface (TTF ou OTF)';

  @override
  String get themeImportSkinBundle => 'Importar um pacote .orskin';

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
    return 'Skin \"$name\" importada';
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
  String get themeValue => 'Valor';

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
  String get themeGeometry => 'Geometria da skin e papel de parede';

  @override
  String get themeCornerRadius => 'Raio dos cantos';

  @override
  String get themeWallpaperOpacity => 'Opacidade do papel de parede';

  @override
  String get themeWallpaperBlur => 'Desfoque do papel de parede';

  @override
  String get themeChooseWallpaper => 'Escolher papel de parede';

  @override
  String get themeChooseDropzone => 'Escolher área de soltar';

  @override
  String get themeChooseFont => 'Escolher fonte';

  @override
  String get themeSidebarTabs => 'Abas da barra lateral';

  @override
  String get themeSidebarTabsHelp =>
      'Desmarque uma aba para ocultá-la da barra lateral e da navegação.';

  @override
  String get themeSaveTheme => 'Salvar tema';

  @override
  String get themeLivePreview => 'Pré-visualização ao vivo';

  @override
  String get settingsLanguage => 'Idioma';

  @override
  String get settingsAudioCodec => 'Codec de áudio de CD (CHD)';

  @override
  String get settingsCodecFlac => 'Sem perdas (FLAC) - Recomendado';

  @override
  String get settingsCodecVorbis => 'Compressão máxima (Vorbis)';

  @override
  String get settingsVerifySub =>
      'Executa chdman verify nos arquivos CHD recém-criados';

  @override
  String get settingsSameFolder => 'Mesma pasta do arquivo de origem';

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
  String get settingsRaSaved => 'Credenciais do RetroAchievements salvas';

  @override
  String get settingsHasheous => 'Hasheous';

  @override
  String get settingsHasheousEnable => 'Ativar pesquisa de hash do Hasheous';

  @override
  String get settingsHasheousSub =>
      'Identifica jogos transmitindo o SHA-1 da ROM para hasheous.org. Desativado por padrão; apenas o hash do seu arquivo é enviado.';

  @override
  String get batchTitle => 'Lote concluído! 🎉';

  @override
  String batchSaved(String amount) {
    return 'Você acabou de economizar $amount';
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
      other: 'arquivos',
      one: 'arquivo',
    );
    return 'Todos os $count $_temp0 foram processados com sucesso!';
  }

  @override
  String get batchAwesome => 'Incrível!';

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
      'Nenhuma correspondência encontrada nos bancos de dados de preservação.';

  @override
  String get toolsTabCue => 'Editor de CUE';

  @override
  String get toolsTabRenamer => 'Renomeador de ROM';

  @override
  String get toolsTab1g1r => 'Limpador 1G1R';

  @override
  String get toolsTabHasher => 'Hasher de ROM';

  @override
  String get toolsWatchTitle => 'Pasta monitorada';

  @override
  String get toolsArcadeTitle => 'Arcade / MAME';

  @override
  String get toolsHasherIntro =>
      'Calcula CRC32, MD5, SHA-1 e SHA-256 em uma única passagem de streaming.';

  @override
  String get toolsHasherDrop => 'Arraste uma ROM aqui ou clique para procurar';

  @override
  String get toolsChooseFile => 'Escolher arquivo';

  @override
  String get toolsComputeHashes => 'Calcular hashes';

  @override
  String get toolsResults => 'Resultados';

  @override
  String get toolsCopyAll => 'Copiar tudo';

  @override
  String get toolsFileSize => 'Tamanho do arquivo';

  @override
  String get toolsIdentifying => 'Identificando…';

  @override
  String get toolsIdentifyGame => 'Identificar jogo (Hasheous)';

  @override
  String get toolsHasheousHint =>
      'Envia o SHA-1 do arquivo para hasheous.org. Ative em Configurações → Recursos online.';

  @override
  String get toolsWatchStopped => 'Monitoramento interrompido.';

  @override
  String get toolsWatchNeedFolders =>
      'Selecione primeiro uma pasta de entrada e uma de saída.';

  @override
  String get toolsChooseFolder => 'Escolher pasta…';

  @override
  String get toolsWatchIntro =>
      'Converte ROMs automaticamente à medida que chegam a uma pasta.';

  @override
  String get toolsInputFolder => 'Pasta de entrada';

  @override
  String get toolsOutputFolder => 'Pasta de saída';

  @override
  String get toolsTargetFormat => 'Formato de destino';

  @override
  String get toolsDeleteSource => 'Excluir origem após a conversão';

  @override
  String get toolsStopWatching => 'Parar monitoramento';

  @override
  String get toolsStartWatching => 'Iniciar monitoramento';

  @override
  String get toolsActive => 'Ativo';

  @override
  String get toolsLiveLog => 'Log ao vivo';

  @override
  String get toolsNoActivity => 'Nenhuma atividade ainda.';

  @override
  String themeSaved(String name) {
    return 'Tema \"$name\" salvo!';
  }

  @override
  String get toolsClearCompleted => 'Limpar concluídos';

  @override
  String get toolsOpenCue => 'Abrir .cue';

  @override
  String get toolsSave => 'Salvar';

  @override
  String get toolsSelectMameDat => 'Selecionar arquivo MAME XML / DAT';

  @override
  String get toolsNoDatSelected => 'Nenhum DAT selecionado';

  @override
  String get toolsSelectArcadeRomsFolder =>
      'Selecionar pasta de ROMs de arcade';

  @override
  String get toolsNoFolderSelected => 'Nenhuma pasta selecionada';

  @override
  String get toolsAuditArcadeCollection => 'Auditar coleção de arcade';

  @override
  String get toolsArcadeIntro =>
      'Audita conjuntos de ROMs de arcade com um MAME XML / Logiqx DAT: verifica os CRC dos chips, as dependências de BIOS / pai e as imagens CHD.';

  @override
  String get toolsArcadeManagerTitle => 'Gerenciador de Arcade / MAME';

  @override
  String get toolsAuditingCollection => 'Auditando coleção…';

  @override
  String toolsAuditFailed(String error) {
    return 'Falha na auditoria: $error';
  }

  @override
  String get toolsSelectFolder => 'Selecionar pasta';

  @override
  String get toolsImportDat => 'Importar DAT';

  @override
  String get toolsRomCollectionFolder => 'Pasta da coleção de ROMs';

  @override
  String get toolsDatLibrary => 'Biblioteca de DAT';

  @override
  String get toolsRomFolder => 'Pasta de ROMs';

  @override
  String get toolsScan => 'Escanear';

  @override
  String get toolsDryRun => 'Simulação';

  @override
  String get toolsDryRunPreview => 'Simulação / Pré-visualização';

  @override
  String get toolsNoDatsImported =>
      'Nenhum DAT importado ainda. Importe um arquivo DAT No-Intro ou Redump.';

  @override
  String get toolsRegionPriorityOrder => 'Ordem de prioridade de regiões';

  @override
  String get toolsDatImported => 'DAT importado com sucesso';

  @override
  String toolsImportFailed(String error) {
    return 'Falha na importação: $error';
  }

  @override
  String get toolsScanning => 'Escaneando...';

  @override
  String toolsScanFailed(String error) {
    return 'Falha no escaneamento: $error';
  }

  @override
  String get toolsSimulating => 'Simulando...';

  @override
  String get toolsRenaming => 'Renomeando...';

  @override
  String toolsFilesWouldBeRenamed(int count) {
    return '$count arquivos seriam renomeados (simulação)';
  }

  @override
  String toolsFilesRenamed(int count) {
    return '$count arquivos renomeados com sucesso';
  }

  @override
  String toolsRenameFailed(String error) {
    return 'Falha na renomeação: $error';
  }

  @override
  String get toolsPreviewRename => 'Pré-visualizar renomeação';

  @override
  String get toolsRename => 'Renomear';

  @override
  String toolsResultsSummary(int matched, int unmatched) {
    return 'Resultados: $matched correspondentes · $unmatched não correspondentes';
  }

  @override
  String get toolsMissingChdDisks => 'Discos CHD ausentes';

  @override
  String get toolsRequiredChdImage => 'imagem CHD obrigatória';

  @override
  String get settingsPerformance => 'Desempenho';

  @override
  String get settingsSimdMode => 'Modo SIMD (CHD Turbo)';

  @override
  String get settingsSimdModeSub =>
      'Acelere a criação e extração de CHD com uma compilação do chdman otimizada para SIMD.';

  @override
  String get settingsSimdModeInfoTooltip => 'Sobre o modo SIMD';

  @override
  String get settingsSimdModeInfoBody =>
      'O modo SIMD usa uma compilação separada do chdman-simd em x86_64. Ele adiciona um pipeline de triplo buffer que descompacta os próximos hunks do CHD enquanto calcula o hash do atual, hash AVX2 e SHA-NI com despacho em tempo de execução, inflate com zlib-ng e ajustes de FLAC/LZMA. A criação e extração de CHD normalmente ficam até ~3x mais rápidas, enquanto a saída .chd permanece idêntica byte a byte. CPUs sem AVX2 ou SHA-NI usam automaticamente caminhos SSE2 otimizados. Em ARM64, ou quando o chdman-simd não está instalado, o OpenROM volta automaticamente ao binário chdman padrão.';

  @override
  String get pluginRunAction => 'Executar';

  @override
  String get pluginRunning => 'Executando...';

  @override
  String pluginRunSuccess(String name) {
    return '$name concluído com sucesso';
  }

  @override
  String pluginRunFailed(String error) {
    return 'A ação do plugin falhou: $error';
  }

  @override
  String get pluginTrustVerified => 'Editor verificado';

  @override
  String get pluginTrustScript =>
      'Plugin de script — executa código neste dispositivo';

  @override
  String get pluginTrustUnverified => 'Editor não verificado';

  @override
  String get pluginUiTitle => 'Plugin';

  @override
  String get pluginUiDescription => 'Preencha os campos e execute uma ação.';

  @override
  String get pluginUiSelectFile => 'Selecionar arquivo';

  @override
  String get pluginUiSelectFiles => 'Selecionar arquivos';

  @override
  String get pluginUiSaveFile => 'Escolher arquivo de saída';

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
  String get pluginUiNoUi => 'Este plugin não fornece uma interface.';

  @override
  String get pluginUiRequiredFields =>
      'Preencha os campos obrigatórios primeiro.';

  @override
  String get pluginUiLog => 'Saída';

  @override
  String pluginUiExitCode(int code) {
    return 'Código de saída: $code';
  }

  @override
  String get pluginUiScriptWarning =>
      'Este plugin executa um script fora do sandbox do OpenROM. Execute apenas plugins confiáveis.';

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
  String get patcherNamingPatch => 'Nome do arquivo de patch';

  @override
  String get patcherArchiveRom => 'Arquivo — a ROM é aplicada no local';

  @override
  String get patcherBatchBuild => 'Criação em lote';

  @override
  String get patcherBatchHint => 'Crie um patch para cada ROM modificada';

  @override
  String get patcherBatchModified => 'ROMs modificadas';

  @override
  String get patcherBatchAddFiles => 'Adicionar arquivos';

  @override
  String get patcherBatchEmpty => 'Nenhuma ROM modificada adicionada.';

  @override
  String get patcherBatchOutputDir => 'Pasta de saída';

  @override
  String get patcherBatchRun => 'Criar patches';

  @override
  String get patcherBatchResults => 'Resultados do lote';

  @override
  String patcherBatchSummary(int built, int failed) {
    return 'Criados: $built • Falharam: $failed';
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
  String get presetTitle => 'Predefinição de emulador';

  @override
  String get presetNone => 'Nenhuma';

  @override
  String get presetNoneDesc => 'Usar o formato selecionado nas Configurações.';

  @override
  String get presetAuto => 'Auto (melhor por consola)';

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
  String get deleteSourceAfterConversion => 'Eliminar origem após conversão';

  @override
  String get settingsDeleteSourceSub =>
      'Only after a successful integrity check.';

  @override
  String get settingsDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncTitle => 'Sincronização portátil';

  @override
  String get syncIntro =>
      'Convert and copy only the missing games to an SD card or handheld. Existing target files are skipped.';

  @override
  String get syncSourceFolder => 'Pasta de origem';

  @override
  String get syncTargetFolder => 'Pasta de destino (SD)';

  @override
  String get syncFrontend => 'Estrutura de pastas';

  @override
  String get syncPreset => 'Predefinição';

  @override
  String get syncFrontendNone => 'Flat (no console folders)';

  @override
  String get syncFrontendEsde => 'ES-DE';

  @override
  String get syncFrontendOnion => 'OnionOS';

  @override
  String get syncRaPreferred => 'Preferir edições RetroAchievements';

  @override
  String get syncRaPreferredSub =>
      'When duplicate titles exist, keep the edition RA recognises.';

  @override
  String get syncVerifyAfter => 'Verificar após conversão';

  @override
  String get syncVerifyAfterSub =>
      'Checks CHD/nintool output and CSO data before finishing.';

  @override
  String get syncDeleteSource => 'Eliminar origem após sincronização';

  @override
  String get syncDeleteSourceSub => 'Only after a successful integrity check.';

  @override
  String get syncDeleteSourceWarning =>
      'Warning: source files are permanently deleted. Keep backups.';

  @override
  String get syncEstimate => 'Estimar';

  @override
  String get syncStart => 'Iniciar sincronização';

  @override
  String get syncChooseFolders => 'Choose a source folder and a target folder.';

  @override
  String get syncPlanTitle => 'Plano de sincronização';

  @override
  String syncPlanScanned(String count) {
    return 'Files scanned: $count';
  }

  @override
  String syncPlanRequired(String required, String free) {
    return 'Required: $required - Free: $free';
  }

  @override
  String get syncNotEnoughSpace => 'Espaço livre insuficiente no destino.';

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
  String get cancel => 'Cancelar';

  @override
  String get close => 'Fechar';
}
