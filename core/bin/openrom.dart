// OpenROM CLI — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';
import 'dart:io';

import 'package:args/args.dart';
import 'package:openrom_core/openrom_core.dart';
import 'package:path/path.dart' as p;

final _progressStdout = stdout;

void _renderProgress(String label, double pct, {int width = 28}) {
  final filled = (width * pct / 100).toInt();
  final bar = '█' * filled + '░' * (width - filled);
  final line =
      '\r  \x1B[36m$bar\x1B[0m \x1B[33m${pct.toStringAsFixed(1).padLeft(5)}%\x1B[0m  \x1B[90m$label\x1B[0m';
  _progressStdout.write(line);
}

void _clearProgress() {
  _progressStdout.write('\r${' ' * 80}\r');
}

void _jsonPrint(Map<String, dynamic> obj) {
  print(jsonEncode(obj));
}

OrplugBuilder _builder(bool isJson) => OrplugBuilder(
      log: (msg) {
        if (isJson) {
          _jsonPrint({'type': 'log', 'message': msg});
        } else {
          print(msg);
        }
      },
    );

ArgParser buildParser() {
  final parser = ArgParser()
    ..addOption('input', abbr: 'i', help: 'single input ROM file')
    ..addOption(
      'folder',
      abbr: 'f',
      help: 'convert all supported ROMs in a folder',
    )
    ..addOption(
      'watch',
      help: 'watch a folder and auto-convert new ROMs as they arrive',
    )
    ..addOption(
      'settle-seconds',
      defaultsTo: '3',
      help: 'seconds a new file must stay unchanged before --watch converts it',
    )
    ..addOption('detect', help: 'detect file format and info')
    ..addOption(
      'hash',
      help: 'compute CRC32/MD5/SHA-1/SHA-256 checksums for a ROM file',
    )
    ..addFlag(
      'identify',
      negatable: false,
      help: 'with --hash: identify the ROM via the Hasheous preservation API',
    )
    ..addOption('convert', help: 'single file to convert (alias for --input)')
    ..addMultiOption(
      'compress',
      help: 'file(s) to compress into ZIP or 7Z',
      splitCommas: false,
    )
    ..addMultiOption(
      'extract',
      help: 'file(s) to extract from ZIP or 7Z',
      splitCommas: false,
    )
    ..addMultiOption(
      'm3u',
      help: 'disc file(s) to generate an M3U playlist for',
      splitCommas: false,
    )
    ..addOption('generate-cue', help: 'generate CUE file for a BIN file')
    ..addOption(
      'merge-bins',
      help: 'merge multi-track BIN files referenced by CUE',
    )
    ..addOption('detect-header', help: 'detect copier header on ROM file')
    ..addOption('tool-path', help: 'get resolved path for a tool')
    ..addOption('remove-header', help: 'remove copier header from ROM file')
    ..addOption(
      'import-dat',
      help: 'import a No-Intro or Redump DAT file into OpenROM',
    )
    ..addOption(
      'scan-roms',
      help: 'scan a ROM folder against imported DATs and show matches',
    )
    ..addOption(
      'rename-roms',
      help: 'rename ROMs in a folder to canonical DAT names',
    )
    // MAME / Arcade auditor
    ..addFlag(
      'audit-mame',
      negatable: false,
      help: 'audit an arcade ROM folder against a MAME XML / Logiqx DAT '
          '(used with --dat and --folder)',
    )
    ..addOption(
      'dat',
      help: 'path to a MAME XML or Logiqx DAT file (used with --audit-mame)',
    )
    ..addFlag(
      'only-present',
      negatable: false,
      help: 'with --audit-mame: only report sets whose zip is present',
    )
    ..addFlag(
      'no-crc-check',
      negatable: false,
      help: 'with --audit-mame: match ROMs by size only, ignoring CRC',
    )
    ..addFlag(
      'include-bios',
      negatable: false,
      help: 'with --audit-mame: include BIOS / device-only sets',
    )
    // Plugin Management
    ..addOption('install-plugin', help: 'install a plugin from a .orplug file')
    ..addFlag('list-plugins',
        negatable: false, help: 'list all installed plugins')
    ..addOption('remove-plugin', help: 'uninstall a plugin by ID')
    // Plugin developer tooling (orplug-builder)
    ..addOption(
      'plugin-init',
      help: 'scaffold a new plugin folder at the given directory',
    )
    ..addOption(
      'plugin-validate',
      help: 'validate a plugin folder or .orplug archive',
    )
    ..addOption(
      'plugin-pack',
      help: 'package a plugin folder into a .orplug archive',
    )
    ..addOption('name', help: 'plugin display name (used with --plugin-init)')
    ..addOption('id', help: 'plugin id (used with --plugin-init)')
    ..addOption(
      'category',
      help: 'storefront category (Nintendo, Sega, PlayStation, Xbox, '
          'Utility, Patchers)',
    )
    ..addOption('out', help: 'output path for --plugin-pack (.orplug)')
    ..addOption(
      'deeplink',
      help: 'resolve an openrom:// URL (e.g. openrom://install/<id>)',
    )
    // Dreamcast DCP patch
    ..addOption(
      'dcp',
      help: 'apply a Dreamcast DCP patch (.dcp) to an extracted disc directory',
    )
    ..addOption(
      'disc-dir',
      help: 'extracted Dreamcast disc directory (used with --dcp)',
    )
    // IP.BIN editor
    ..addOption(
      'read-ipbin',
      help: 'read and display IP.BIN fields from a standalone IP.BIN or GDI',
    )
    ..addOption('read-gdi', help: 'read and display GDI tracks')
    ..addOption('write-ipbin', help: 'IP.BIN file to modify')
    ..addOption('set-title', help: 'set game title in IP.BIN')
    ..addOption('set-region', help: 'set region code (e.g. JUE)')
    ..addFlag('set-vga', negatable: false, help: 'enable VGA in IP.BIN')
    ..addFlag(
      'region-free',
      negatable: false,
      help: 'enable all regions in IP.BIN',
    )
    // Options
    ..addOption(
      'format',
      abbr: 'F',
      help: 'output format: CHD, CSO, ZSO, ECM, ISO, BIN, BIN/CUE, XISO, ZIP',
    )
    ..addOption('force-platform', help: 'override automatic platform detection')
    ..addOption(
      'media',
      help: 'media type override for CHD creation: cd or dvd',
    )
    ..addOption(
      'audio-codec',
      defaultsTo: 'flac',
      help: 'CD audio codec for CHD: flac | vorbis',
    )
    ..addOption('1g1r', help: 'filter 1G1R duplicates in a folder')
    ..addOption(
      'priority',
      defaultsTo: 'USA,Europe,Japan',
      help: 'region priority order for 1G1R filter (comma-separated)',
    )
    ..addFlag(
      'list-dats',
      negatable: false,
      help: 'list all imported DAT files',
    )
    ..addFlag(
      'dry-run',
      negatable: false,
      help: 'simulate rename without actually renaming files',
    )
    ..addFlag(
      'json',
      negatable: false,
      help: 'output results/progress in JSON format',
    )
    ..addOption('output', abbr: 'o', help: 'output directory or file path')
    ..addOption(
      'compression',
      abbr: 'c',
      defaultsTo: 'Normal',
      help: 'compression level: Normal | High | Max',
    )
    ..addOption(
      'level',
      defaultsTo: 'normal',
      help: 'compression level for ZIP tools: fast | normal | ultra',
    )
    ..addFlag(
      'delete-source',
      negatable: false,
      help: 'delete source file(s) after successful operation',
    )
    ..addFlag(
      'no-backup',
      negatable: false,
      help: 'do not keep a .bak backup file when removing header',
    )
    ..addFlag(
      'absolute',
      negatable: false,
      help: 'use absolute file paths in M3U playlist',
    )
    ..addFlag(
      'verify',
      negatable: false,
      help: 'verify CHD integrity after conversion',
    )
    ..addFlag(
      'simd',
      negatable: true,
      defaultsTo: null,
      help: 'use chdman-simd on x86_64 (--no-simd forces standard chdman)',
    )
    ..addFlag(
      'verify-only',
      negatable: false,
      help: 'verify an existing CHD file without converting',
    )
    ..addFlag(
      'list-formats',
      negatable: false,
      help: 'print supported conversion formats and exit',
    )
    ..addFlag(
      'quiet',
      abbr: 'q',
      negatable: false,
      help: 'suppress per-job log output',
    )
    ..addFlag(
      'help',
      abbr: 'h',
      negatable: false,
      help: 'show this help message',
    )
    ..addFlag('version', abbr: 'v', negatable: false, help: 'show version');

  return parser;
}

void printUsage(ArgParser parser, {bool toStderr = false}) {
  final out = toStderr ? stderr : stdout;
  out.writeln('OpenROM CLI — Universal ROM Compression Suite');
  out.writeln();
  out.writeln('Usage: openrom-core [options]');
  out.writeln();
  out.writeln(parser.usage);
}

Future<void> main(List<String> args) async {
  // The Dart VM ignores an `int` returned from `main` (both JIT and AOT), so
  // propagate the exit code explicitly.
  exitCode = await _runCli(args);
}

Future<int> _runCli(List<String> args) async {
  final parser = buildParser();

  if (args.isEmpty) {
    printUsage(parser);
    return 0;
  }

  final ArgResults results;
  try {
    results = parser.parse(args);
  } catch (e) {
    stderr.writeln('Error parsing arguments: $e');
    printUsage(parser, toStderr: true);
    return 2;
  }

  // `--help` and `--version` exit before any side effects (e.g. loading
  // installed plugins) so their output stays clean.
  if (results['help'] == true) {
    printUsage(parser);
    return 0;
  }

  if (results['version'] == true) {
    final version = readAppVersion();
    print(version == 'unknown' ? 'OpenROM' : 'OpenROM v$version');
    return 0;
  }

  // Auto-load installed plugins
  await PluginManager.instance.loadInstalledPlugins();

  final isJson = results['json'] == true;
  final bool? simdMode = results['simd'] as bool?;

  if (results['install-plugin'] != null) {
    final pluginPath = results['install-plugin'] as String;
    final ok = await PluginManager.instance.installPlugin(pluginPath);
    if (isJson) {
      _jsonPrint({'type': 'done', 'success': ok});
    } else {
      print(ok
          ? '✅ Plugin installed successfully.'
          : '❌ Failed to install plugin.');
    }
    return ok ? 0 : 1;
  }

  if (results['list-plugins'] == true) {
    final plugins = PluginManager.instance.installedPlugins;
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': true,
        'plugins': plugins.map((p) => p.toJson()).toList(),
      });
    } else {
      if (plugins.isEmpty) {
        print('No plugins installed.');
      } else {
        print('Installed Plugins:');
        for (final plug in plugins) {
          print(
              '  - ${plug.name} (${plug.id}) v${plug.version} by ${plug.author}');
          if (plug.description.isNotEmpty) {
            print('    ${plug.description}');
          }
        }
      }
    }
    return 0;
  }

  if (results['remove-plugin'] != null) {
    final pluginId = results['remove-plugin'] as String;
    final ok = await PluginManager.instance.uninstallPlugin(pluginId);
    if (isJson) {
      _jsonPrint({'type': 'done', 'success': ok});
    } else {
      print(ok
          ? '✅ Plugin "$pluginId" removed.'
          : '❌ Failed to remove plugin "$pluginId".');
    }
    return ok ? 0 : 1;
  }

  if (results['plugin-init'] != null) {
    final target = results['plugin-init'] as String;
    final builder = _builder(isJson);
    final res = builder.init(
      target,
      name: results['name'] as String?,
      id: results['id'] as String?,
      category: results['category'] as String?,
    );
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': res.success,
        if (res.error != null) 'error': res.error,
        if (res.outputPath != null) 'path': res.outputPath,
        'warnings': res.warnings,
      });
    } else if (res.success) {
      print('✅ Scaffolded plugin at ${res.outputPath}');
      for (final w in res.warnings) {
        print('  • $w');
      }
    } else {
      print('❌ ${res.error}');
    }
    return res.success ? 0 : 1;
  }

  if (results['plugin-validate'] != null) {
    final target = results['plugin-validate'] as String;
    final builder = _builder(isJson);
    final res = builder.validate(target);
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': res.success,
        'errors': res.errors,
        'warnings': res.warnings,
      });
    } else if (res.success) {
      print('✅ Plugin is valid.');
      for (final w in res.warnings) {
        print('  ⚠ $w');
      }
    } else {
      print('❌ Plugin validation failed:');
      for (final e in res.errors) {
        print('  • $e');
      }
      for (final w in res.warnings) {
        print('  ⚠ $w');
      }
    }
    return res.success ? 0 : 1;
  }

  if (results['plugin-pack'] != null) {
    final source = results['plugin-pack'] as String;
    final builder = _builder(isJson);
    final res = builder.pack(source, outputPath: results['out'] as String?);
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': res.success,
        if (res.error != null) 'error': res.error,
        if (res.outputPath != null) 'output': res.outputPath,
        if (res.archiveSha256 != null) 'sha256': res.archiveSha256,
        'size': res.archiveSize,
        'warnings': res.warnings,
        if (res.marketplaceEntry != null) 'marketplace': res.marketplaceEntry,
      });
    } else if (res.success) {
      print('✅ Packed: ${res.outputPath}');
      print('  SHA-256: ${res.archiveSha256}');
      print('  Size: ${res.archiveSize} bytes');
      for (final w in res.warnings) {
        print('  ⚠ $w');
      }
      print('');
      print('Marketplace entry (paste into store_manifest.json):');
      print(const JsonEncoder.withIndent('  ').convert(res.marketplaceEntry));
    } else {
      print('❌ ${res.error}');
      for (final w in res.warnings) {
        print('  ⚠ $w');
      }
    }
    return res.success ? 0 : 1;
  }

  if (results['deeplink'] != null) {
    final target = DeepLink.parse(results['deeplink'] as String);
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': target != null,
        if (target != null) 'action': target.action.name,
        if (target != null) 'id': target.id,
      });
    } else if (target != null) {
      print('${target.action.name}: ${target.id}');
    } else {
      print('❌ Not a valid openrom:// link.');
    }
    return target != null ? 0 : 1;
  }

  if (results['tool-path'] != null) {
    final pStr = getToolPath(results['tool-path'] as String);
    if (isJson) {
      _jsonPrint({'path': pStr});
    } else {
      print(pStr);
    }
    return 0;
  }

  if (results['hash'] != null) {
    final target = results['hash'] as String;
    final hasher = RomHasher();
    final res = await hasher.hashFile(
      target,
      onProgress: (pct) {
        if (isJson) {
          _jsonPrint({
            'type': 'progress',
            'file': p.basename(target),
            'percent': pct,
          });
        } else {
          _renderProgress(p.basename(target), pct);
        }
      },
    );
    if (!isJson) _clearProgress();
    if (res == null) {
      if (isJson) {
        _jsonPrint({
          'type': 'error',
          'message': 'File not found: $target',
        });
      } else {
        print('Error: File not found: $target');
      }
      return 2;
    }
    if (isJson) {
      _jsonPrint({
        'type': 'result',
        'action': 'hash',
        'file': target,
        ...res.toJson(),
      });
    } else {
      print('File:   $target');
      print('Size:   ${res.size} bytes (${res.sizeHuman})');
      print('CRC32:  ${res.crc32}');
      print('MD5:    ${res.md5}');
      print('SHA-1:  ${res.sha1}');
      print('SHA-256:${res.sha256}');
    }

    if (results['identify'] == true) {
      final client = HasheousClient();
      final lookup = await client.lookupByHash(
        sha1: res.sha1,
        md5: res.md5,
        crc: res.crc32,
      );
      client.close();

      if (isJson) {
        _jsonPrint({
          'type': 'identification',
          ...lookup.toJson(),
        });
      } else if (lookup.matched && lookup.match != null) {
        final m = lookup.match!;
        print('');
        print('Identified: ${m.gameName}');
        print('  ROM:      ${m.romName}');
        print('  Platform: ${m.platform}');
        if (m.region != null) print('  Region:   ${m.region}');
        print('  Source:   ${m.sourceDat}');
        if (lookup.sources.length > 1) {
          print('  Also in:  ${lookup.sources.skip(1).join(', ')}');
        }
      } else if (lookup.hasError) {
        print('');
        print('Identification unavailable: ${lookup.error}');
      } else {
        print('');
        print('No match found in preservation databases.');
      }
    }
    return 0;
  }

  if (results['detect'] != null) {
    final info = detectFile(results['detect'] as String);
    info['filepath'] = results['detect'];
    info['filename'] = p.basename(results['detect'] as String);
    if (isJson) {
      _jsonPrint(info);
    } else {
      print('File: ${info['filename']}');
      print('  Format: ${info['format']}');
      print('  Platform: ${info['platform']}');
      print('  Size: ${info['size_str']}');
      print('  Valid targets: ${(info['valid_targets'] as List).join(', ')}');
    }
    return info.containsKey('error') ? 2 : 0;
  }

  if (results['list-formats'] == true) {
    print('\nSupported conversions:\n');
    conversionMap.forEach((src, targets) {
      print('  ${src.padRight(8)}  →  ${targets.join(', ')}');
    });
    return 0;
  }

  if (results['verify-only'] == true) {
    final file = (results['input'] ?? results['convert']) as String?;
    if (file == null) {
      if (isJson) {
        _jsonPrint({
          'type': 'error',
          'message': '--verify-only requires --input FILE',
        });
      } else {
        print('Error: --verify-only requires --input FILE');
      }
      return 2;
    }
    final ok = verifyChd(
      file,
      simdMode: simdMode,
      onLog: (msg) {
        if (isJson) {
          _jsonPrint({'type': 'log', 'message': msg});
        } else {
          print('  $msg');
        }
      },
    );
    if (isJson) {
      _jsonPrint({'type': 'done', 'success': ok});
    } else {
      print(ok ? '✅ CHD is valid.' : '❌ CHD verification failed.');
    }
    return ok ? 0 : 1;
  }

  if ((results['compress'] as List<String>).isNotEmpty) {
    final files = results['compress'] as List<String>;
    final fmt = (results['format'] as String?) ?? 'zip';
    final level = results['level'] as String;
    final del = results['delete-source'] == true;
    final outDir = results['output'] as String?;

    int failed = 0;

    for (final file in files) {
      final job = CompressionJob(
        filepath: file,
        outputDir: outDir ?? p.dirname(p.canonicalize(file)),
        format: fmt,
        level: level,
        deleteSource: del,
      );
      final compressor = Compressor(
        onLog: (msg) {
          if (isJson) _jsonPrint({'type': 'log', 'message': msg});
        },
        onProgress: (j, pct) {
          if (isJson) {
            _jsonPrint({
              'type': 'progress',
              'file': p.basename(j.filepath),
              'percent': pct,
            });
          } else {
            _renderProgress(p.basename(j.filepath), pct);
          }
        },
      );

      final ok = compressor.compress(job);
      if (!isJson) _clearProgress();
      if (ok) {
        if (isJson) _jsonPrint({'type': 'done', 'success': true});
      } else {
        failed++;
        if (isJson) {
          _jsonPrint({'type': 'done', 'success': false, 'error': job.error});
        } else {
          print('❌ Compression failed: ${job.error ?? "unknown error"}');
        }
      }
    }
    return failed == 0 ? 0 : 1;
  }

  if ((results['extract'] as List<String>).isNotEmpty) {
    final files = results['extract'] as List<String>;
    final del = results['delete-source'] == true;
    final outDir = results['output'] as String?;

    int failed = 0;

    for (final file in files) {
      final job = CompressionJob(
        filepath: file,
        outputDir: outDir ?? p.dirname(p.canonicalize(file)),
        format: 'extract',
        deleteSource: del,
      );
      final compressor = Compressor(
        onLog: (msg) {
          if (isJson) _jsonPrint({'type': 'log', 'message': msg});
        },
        onProgress: (j, pct) {
          if (isJson) {
            _jsonPrint({
              'type': 'progress',
              'file': p.basename(j.filepath),
              'percent': pct,
            });
          } else {
            _renderProgress(p.basename(j.filepath), pct);
          }
        },
      );

      final ok = compressor.extract(job);
      if (!isJson) _clearProgress();
      if (ok) {
        if (isJson) _jsonPrint({'type': 'done', 'success': true});
      } else {
        failed++;
        if (isJson) {
          _jsonPrint({'type': 'done', 'success': false, 'error': job.error});
        } else {
          print('❌ Extraction failed: ${job.error ?? "unknown error"}');
        }
      }
    }
    return failed == 0 ? 0 : 1;
  }

  if ((results['m3u'] as List<String>).isNotEmpty) {
    final discFiles = results['m3u'] as List<String>;
    final out = results['output'] as String? ??
        p.dirname(p.canonicalize(discFiles.first));
    final rel = results['absolute'] != true;
    try {
      final m3uFile = generateM3u(
        discFiles: discFiles,
        outputPath: out,
        relative: rel,
      );
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': true, 'output': m3uFile});
      } else {
        print('✅ Created M3U playlist: $m3uFile');
      }
      return 0;
    } catch (e) {
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ Failed to generate M3U — $e');
      }
      return 2;
    }
  }

  if (results['generate-cue'] != null) {
    final file = results['generate-cue'] as String;
    final out = results['output'] as String?;
    try {
      final mode = detectBinMode(file);
      final cueFile = generateCue(file, outputDir: out);
      if (isJson) {
        _jsonPrint({
          'type': 'done',
          'success': true,
          'output': cueFile,
          'detected_mode': mode,
        });
      } else {
        print('Detected mode: $mode');
        print('✅ Created CUE: $cueFile');
      }
      return 0;
    } catch (e) {
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ Failed to generate CUE — $e');
      }
      return 2;
    }
  }

  if (results['merge-bins'] != null) {
    final cue = results['merge-bins'] as String;
    final out = results['output'] as String?;
    try {
      final tracks = parseCue(cue);
      final res = mergeBins(
        cue,
        outputDir: out,
        onProgress: (pct) {
          if (isJson) {
            _jsonPrint({
              'type': 'progress',
              'file': p.basename(cue),
              'percent': pct,
            });
          } else {
            _renderProgress(p.basename(cue), pct);
          }
        },
      );
      if (!isJson) _clearProgress();
      if (isJson) {
        _jsonPrint({
          'type': 'done',
          'success': true,
          'merged_bin': res.mergedBinPath,
          'merged_cue': res.mergedCuePath,
          'tracks_count': tracks.length,
        });
      } else {
        print('✅ Merged: ${res.mergedBinPath}');
      }
      return 0;
    } catch (e) {
      if (!isJson) _clearProgress();
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ Failed to merge BINs — $e');
      }
      return 2;
    }
  }

  if (results['detect-header'] != null) {
    final file = results['detect-header'] as String;
    final res = detectHeader(file);
    if (res == null) {
      if (isJson) {
        _jsonPrint({
          'type': 'done',
          'success': false,
          'error': 'No header detected or unsupported format',
        });
      } else {
        print('No copier header detected or file format unsupported.');
      }
      return 1;
    }
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': true,
        'system': res['system'],
        'header_size': res['header_size'],
        'has_header': res['has_header'],
        'confidence': res['confidence'],
      });
    } else {
      print('System: ${res['system']}');
      print('Header Found: ${res['has_header']} (${res['header_size']} bytes)');
      print('Confidence: ${res['confidence']}');
    }
    return 0;
  }

  if (results['remove-header'] != null) {
    final file = results['remove-header'] as String;
    final out = results['output'] as String?;
    final noBak = results['no-backup'] == true;
    try {
      final cleanRom = removeHeader(file, outputDir: out, backup: !noBak);
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': true, 'output': cleanRom});
      } else {
        print('✅ Clean ROM: $cleanRom');
      }
      return 0;
    } catch (e) {
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ Failed to remove header — $e');
      }
      return 2;
    }
  }

  if (results['1g1r'] != null) {
    final folder = results['1g1r'] as String;
    final priorityStr = (results['priority'] as String?) ?? 'USA,Europe,Japan';
    final priorityList = priorityStr.split(',').map((s) => s.trim()).toList();
    final dry = results['dry-run'] == true;

    try {
      final summary = filter1G1R(
        folderPath: folder,
        regionPriority: priorityList,
        dryRun: dry,
      );
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': true, ...summary.toJson()});
      } else {
        print('1G1R Filter ${dry ? "[DRY RUN] " : ""}Results for $folder:');
        print('  Total Files: ${summary.totalFiles}');
        print('  Kept: ${summary.keptCount}');
        print('  Moved Duplicates: ${summary.movedCount}');
        for (final r in summary.results) {
          if (r.isWinner) {
            print('  ✅ Kept: ${r.filename}');
          } else {
            print('  📁 Duplicate -> ${r.filename} (${r.reason})');
          }
        }
      }
      return 0;
    } catch (e) {
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ 1G1R filter failed: $e');
      }
      return 2;
    }
  }

  if (results['import-dat'] != null) {
    final dat = results['import-dat'] as String;
    try {
      final info = await importDat(dat);
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': true, ...info});
      } else {
        print('✅ Imported: ${info['name']}');
      }
      return 0;
    } catch (e) {
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ $e');
      }
      return 2;
    }
  }

  if (results['list-dats'] == true) {
    final dats = await listDats();
    if (isJson) {
      _jsonPrint({'type': 'done', 'success': true, 'dats': dats});
    } else {
      if (dats.isEmpty) {
        print('No DATs imported yet.');
      } else {
        print('Imported DATs:');
        for (final d in dats) {
          print(
            '  ${d['name']} (Source: ${d['source']}, Games: ${d['game_count']})',
          );
        }
      }
    }
    return 0;
  }

  if (results['scan-roms'] != null) {
    final folder = results['scan-roms'] as String;
    final dats = await listDats();
    if (dats.isEmpty) {
      if (isJson) {
        _jsonPrint({'type': 'error', 'message': 'No DATs imported.'});
      } else {
        print('No DATs imported.');
      }
      return 2;
    }
    final datPaths = dats.map((d) => d['stored_path'] as String).toList();
    await scanFolder(
      folder,
      datPaths,
      onProgress: (fname, pct) {
        if (isJson) {
          _jsonPrint({'type': 'progress', 'file': fname, 'percent': pct});
        } else {
          _renderProgress(fname, pct);
        }
      },
      onResult: (r) {
        if (!isJson) _clearProgress();
        if (r.error.isNotEmpty) {
          if (isJson) {
            _jsonPrint({
              'type': 'result',
              'file': r.filename,
              'matched': false,
              'error': r.error,
            });
          } else {
            print('  ✗ ${r.filename} (${r.error})');
          }
        } else if (r.matched) {
          if (isJson) {
            _jsonPrint({
              'type': 'result',
              'file': r.filename,
              'matched': true,
              'canonical_name': r.canonicalName,
              'crc32': r.crc32,
              'suggested_filename': r.suggestedFilename,
            });
          } else {
            print('  ✅ ${r.filename} -> ${r.suggestedFilename}');
          }
        } else {
          if (isJson) {
            _jsonPrint({
              'type': 'result',
              'file': r.filename,
              'matched': false,
              'crc32': r.crc32,
            });
          } else {
            print('  ? ${r.filename} [${r.crc32}]');
          }
        }
      },
    );
    return 0;
  }

  if (results['rename-roms'] != null) {
    final folder = results['rename-roms'] as String;
    final dry = results['dry-run'] == true;
    final dats = await listDats();
    if (dats.isEmpty) {
      if (isJson) {
        _jsonPrint({'type': 'error', 'message': 'No DATs imported.'});
      } else {
        print('No DATs imported.');
      }
      return 2;
    }
    final datPaths = dats.map((d) => d['stored_path'] as String).toList();
    final scanResults = await scanFolder(folder, datPaths);
    final renames = renameRoms(scanResults, dryRun: dry);
    for (final r in renames) {
      final oldF = p.basename(r.originalPath);
      final newF = p.basename(r.newPath);
      if (isJson) {
        _jsonPrint({
          'type': 'rename',
          'from': oldF,
          'to': newF,
          'success': r.success,
          'dry_run': dry,
          'error': r.error,
        });
      } else {
        print('  ${dry ? "[DRY] " : ""}$oldF -> $newF');
      }
    }
    return 0;
  }

  if (results['audit-mame'] == true) {
    final datPath = results['dat'] as String?;
    final folder = results['folder'] as String?;
    if (datPath == null || folder == null) {
      const msg = '--audit-mame requires --dat DATFILE and --folder DIR';
      if (isJson) {
        _jsonPrint({'type': 'error', 'message': msg});
      } else {
        print('Error: $msg');
      }
      return 2;
    }

    final auditOptions = MameAuditOptions(
      verifyCrc: results['no-crc-check'] != true,
      onlyPresentSets: results['only-present'] == true,
      includeBiosSets: results['include-bios'] == true,
    );

    try {
      final report = await auditMameCollection(
        datPath: datPath,
        folder: folder,
        options: auditOptions,
        onProgress: (stage, done, total) {
          if (isJson) {
            _jsonPrint({
              'type': 'progress',
              'stage': stage,
              'done': done,
              if (total > 0) 'total': total,
            });
          } else if (stage == 'audit' && total > 0) {
            _renderProgress(
                'auditing ${p.basename(folder)}', done / total * 100.0);
          }
        },
      );
      if (!isJson) _clearProgress();

      if (isJson) {
        _jsonPrint(
            {'type': 'result', 'action': 'audit-mame', ...report.toJson()});
      } else {
        print('MAME Audit — ${report.datName}');
        print('  Folder: ${report.folder}');
        print('  Total games: ${report.total}');
        print('  🟢 Complete:       ${report.completeCount}');
        print('  🟡 Missing BIOS:   ${report.missingBiosCount}');
        print('  🟡 Missing Parent: ${report.missingParentCount}');
        print('  🔴 Incomplete:     ${report.incompleteCount}');
        print('  💽 Missing CHD:    ${report.missingChdCount}');
        print('  🔴 Missing Set:    ${report.missingCount}');
        if (report.errorCount > 0) {
          print('  ⚠️  Unreadable:     ${report.errorCount}');
        }
        print('  Health: ${report.healthPercent.toStringAsFixed(1)}%');
        print('');
        for (final r in report.results) {
          if (r.isComplete) continue;
          print('  ${r.status.label}  ${r.name} — ${r.description}');
          print('      ${r.detail}');
        }
      }
      return 0;
    } catch (e) {
      if (!isJson) _clearProgress();
      if (isJson) {
        _jsonPrint({'type': 'done', 'success': false, 'error': e.toString()});
      } else {
        print('❌ MAME audit failed: $e');
      }
      return 2;
    }
  }

  if (results['dcp'] != null) {
    final dcp = results['dcp'] as String;
    final discDir = results['disc-dir'] as String?;
    if (discDir == null) {
      if (isJson) {
        _jsonPrint({
          'type': 'error',
          'message': '--disc-dir is required with --dcp',
        });
      } else {
        stderr.writeln('--disc-dir is required with --dcp');
      }
      return 1;
    }
    final patcher = DcpPatcher(
      onLog: (msg) {
        if (isJson) _jsonPrint({'type': 'log', 'message': msg});
      },
    );
    final res = patcher.apply(
      dcpPath: dcp,
      discDir: discDir,
      outputDir: (results['output'] as String?) ?? p.join(discDir, 'patched'),
    );
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': res['success'],
        'files_patched': res['files_patched'] ?? 0,
        'ipbin_replaced': res['ipbin_replaced'] ?? false,
        'error': res['error'],
      });
    } else {
      print(
        res['success'] == true
            ? '✅ DCP applied.'
            : '❌ DCP failed: ${res['error']}',
      );
    }
    return res['success'] == true ? 0 : 1;
  }

  if (results['read-ipbin'] != null) {
    final file = results['read-ipbin'] as String;
    final fields = readIpbin(file);
    if (isJson) {
      final clean = Map<String, dynamic>.from(fields)
        ..removeWhere((k, v) => k.startsWith('_'));
      _jsonPrint({'type': 'done', 'success': true, 'fields': clean});
    } else {
      fields.forEach((k, v) {
        if (!k.startsWith('_')) print('  $k: $v');
      });
    }
    return 0;
  }

  if (results['read-gdi'] != null) {
    final file = results['read-gdi'] as String;
    final tracks = parseGdi(file);
    print(jsonEncode(tracks.map((t) => t.toJson()).toList()));
    return 0;
  }

  if (results['write-ipbin'] != null) {
    final file = results['write-ipbin'] as String;
    var fields = readIpbin(file);
    if (results['set-title'] != null) {
      final title = results['set-title'] as String;
      fields['product_name'] =
          title.length > 16 ? title.substring(0, 16) : title;
      fields['product_name_2'] = title.length > 16
          ? title.substring(16, title.length > 32 ? 32 : title.length)
          : '';
    }
    if (results['set-region'] != null) {
      final reg = (results['set-region'] as String).toUpperCase();
      final regList = <String>[];
      if (reg.contains('J')) regList.add('Japan');
      if (reg.contains('U')) regList.add('USA');
      if (reg.contains('E')) regList.add('Europe');
      fields['regions'] = regList;
    }
    if (results['region-free'] == true) {
      fields = setRegionFree(fields);
    }
    if (results['set-vga'] == true) {
      fields = setVgaEnabled(fields);
    }
    final out = (results['output'] as String?) ?? file;
    writeIpbin(fields, out);
    if (isJson) {
      _jsonPrint({'type': 'done', 'success': true, 'output': out});
    } else {
      print('✅ IP.BIN written to: $out');
    }
    return 0;
  }

  final watchDir = results['watch'] as String?;
  if (watchDir != null) {
    final targetFmt = (results['format'] as String?) ?? 'CHD';
    final outDir = (results['output'] as String?) ?? watchDir;
    final settle =
        int.tryParse(results['settle-seconds'] as String? ?? '3') ?? 3;

    final daemon = WatchFolderDaemon(
      inputDir: watchDir,
      outputDir: outDir,
      targetFormat: targetFmt,
      compression: results['compression'] as String,
      verify: results['verify'] == true,
      deleteSource: results['delete-source'] == true,
      audioCodec: results['audio-codec'] as String? ?? 'flac',
      simdMode: simdMode,
      settleSeconds: settle,
      onLog: (msg) {
        if (isJson) {
          _jsonPrint({'type': 'log', 'message': msg});
        } else {
          print(msg);
        }
      },
      onProgress: (file, pct) {
        if (isJson) {
          _jsonPrint({'type': 'progress', 'file': file, 'percent': pct});
        } else {
          _renderProgress(file, pct);
        }
      },
      onDone: (file, success, err) {
        if (isJson) {
          _jsonPrint({
            'type': 'done',
            'file': p.basename(file),
            'success': success,
            if (err != null) 'error': err,
          });
        } else {
          print(success
              ? '✅ ${p.basename(file)} → $targetFmt'
              : '❌ ${p.basename(file)} failed: $err');
        }
      },
    );

    // Ctrl+C / SIGTERM stop the daemon cleanly so the process can exit.
    ProcessSignal.sigint.watch().listen((_) async {
      await daemon.stop();
      exit(0);
    });
    if (!Platform.isWindows) {
      ProcessSignal.sigterm.watch().listen((_) async {
        await daemon.stop();
        exit(0);
      });
    }

    await daemon.start();
    return 0;
  }

  final inputFile = (results['input'] ?? results['convert']) as String?;
  final folder = results['folder'] as String?;

  if (inputFile == null && folder == null) {
    if (isJson) {
      _jsonPrint({
        'type': 'error',
        'message': 'Provide --input FILE or --folder DIR',
      });
    } else {
      print('Error: Provide --input FILE or --folder DIR');
    }
    return 2;
  }

  final targetFmt = results['format'] as String?;
  final forcePlat = results['force-platform'] as String?;
  final mediaVal = results['media'] as String?;
  final compLevel = results['compression'] as String;
  final verifyVal = results['verify'] == true;
  final outputDir = results['output'] as String?;

  final jobs = <ConversionJob>[];

  if (inputFile != null) {
    final job = ConversionJob(
      filepath: inputFile,
      outputDir: outputDir ?? p.dirname(p.canonicalize(inputFile)),
      targetFormat: targetFmt ?? 'CHD',
      compression: compLevel,
      verify: verifyVal,
      forcePlatform: forcePlat,
      media: mediaVal,
      audioCodec: results['audio-codec'] as String? ?? 'flac',
      simdMode: simdMode,
    );
    jobs.add(job);
  } else if (folder != null) {
    final items = detectFolder(folder);
    for (final item in items) {
      final job = ConversionJob(
        filepath: item['filepath'] as String,
        outputDir: outputDir ?? folder,
        targetFormat: targetFmt ?? 'CHD',
        compression: compLevel,
        verify: verifyVal,
        forcePlatform: forcePlat,
        media: mediaVal,
        audioCodec: results['audio-codec'] as String? ?? 'flac',
        simdMode: simdMode,
      );
      jobs.add(job);
    }
  }

  if (jobs.isEmpty) {
    const msg =
        'No convertible input found (provide --input FILE or --folder DIR '
        'containing a supported format).';
    if (isJson) {
      _jsonPrint({'type': 'error', 'message': msg});
      _jsonPrint({'type': 'done', 'success': false, 'error': msg});
    } else {
      print('Error: $msg');
    }
    return 2;
  }

  final converter = Converter(
    onLogCb: (msg) {
      if (isJson) _jsonPrint({'type': 'log', 'message': msg});
    },
    onProgress: (job, pct) {
      if (isJson) {
        _jsonPrint({
          'type': 'progress',
          'file': p.basename(job.filepath),
          'percent': pct,
        });
      } else {
        _renderProgress(p.basename(job.filepath), pct);
      }
    },
  );

  int failed = 0;
  final deleteSource = results['delete-source'] == true;
  final single = jobs.length == 1;

  for (final job in jobs) {
    final ok = await converter.convert(job);
    if (!isJson) _clearProgress();
    if (ok) {
      if (deleteSource) {
        try {
          final src = File(job.filepath);
          if (src.existsSync()) {
            src.deleteSync();
            if (isJson) {
              _jsonPrint({
                'type': 'log',
                'message':
                    '[DELETE] Removed source: ${p.basename(job.filepath)}',
              });
            }
          }
        } catch (e) {
          if (isJson) {
            _jsonPrint({
              'type': 'log',
              'message': '[WARN] Could not delete source: $e',
            });
          }
        }
      }
      if (isJson) {
        // A single-job run carries the batch metrics on its completion payload
        // so one-shot consumers (the GUI) get them without a second event.
        _jsonPrint({
          'type': 'done',
          'success': true,
          if (single) ...BatchStats.fromJobs(jobs).toJson(),
        });
      }
    } else {
      failed++;
      if (isJson) {
        final err = job.error ?? 'Conversion failed';
        _jsonPrint({'type': 'error', 'message': err});
        _jsonPrint({
          'type': 'done',
          'success': false,
          'error': err,
          if (single) ...BatchStats.fromJobs(jobs).toJson(),
        });
      }
    }
  }

  if (!single) {
    final stats = BatchStats.fromJobs(jobs);
    if (isJson) {
      _jsonPrint({
        'type': 'done',
        'success': failed == 0,
        'failed': failed,
        ...stats.toJson(),
      });
    } else {
      print(
          'Batch complete: ${stats.jobsCompleted} converted, $failed failed.');
      print('  Space saved: ${stats.bytesSavedReadable} '
          '(${stats.savedPercentageReadable})');
    }
  }

  return failed == 0 ? 0 : 1;
}
