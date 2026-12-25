project('singularity-monitor', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-monitor"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gnome    = import('gnome')

  gtk_dep   = dependency('sit-1')

  gee_dep   = dependency('gee-0.8')

  cairo_dep = dependency('cairo')

  math_dep  = cc.find_library('m')

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  system_dep = dependency('singularity-system-1.0',
    fallback: ['libsingularity', 'libsingularity_system_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  if system_dep.type_name() == 'internal'
    system_vapi_dir = join_paths(meson.current_source_dir(), '..', 'libsingularity', 'src', 'vapi')
    add_project_arguments(['--vapidir=' + system_vapi_dir], language: 'vala')
  endif

  subdir('ui')

  process_model_test = executable('monitor-process-model-test',
    ['legacy/src/models.vala', 'legacy/tests/process_model_test.vala'],
    dependencies: [gtk_dep, gee_dep, cairo_dep, libsingularity_dep],
    install: false)

  test('monitor-process-model', process_model_test)

  resources = gnome.compile_resources(
    'singularity-monitor-resources',
    'resources/dev.sinty.monitor.gresource.xml',
    source_dir: [meson.current_source_dir(), meson.current_build_dir()],
    dependencies: main_ui
  )

  sources = files(
    'legacy/src/main.vala',
    'legacy/src/models.vala',
    'legacy/src/window.vala',
    'legacy/src/app.vala',
    'legacy/src/search_provider.vala',
    'legacy/src/agent_intents.vala',
  )

  executable('singularity-monitor',
    sources + [resources],
    dependencies: [gtk_dep, gee_dep, math_dep, libsingularity_dep, system_dep],
    vala_args: ['--pkg=posix'],
    install: true
  )

  shared_module('singularity-monitor-widget',
    files('legacy/widget/system_stats_widget.vala'),
    dependencies: [gtk_dep, cairo_dep, libsingularity_dep, system_dep],
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-monitor', check: true)
  custom_target('singularity-monitor',
    output: 'singularity-monitor',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-monitor',
              '--backend', 'llvm', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-monitor',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

cc       = meson.get_compiler('c')

foundation_widget = get_option('foundation_widget')

if not get_option('legacy_vala') and foundation_widget == ''
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'widget', check: true)
  widget_bundle = custom_target('widget-bundle',
    output: 'widget-bundle',
    command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'widget',
              '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
    build_always_stale: true
  )
  custom_target('widget-module',
    input: widget_bundle,
    output: 'libsingularity-monitor-widget.so',
    command: ['cp', '@INPUT@' / 'lib' / 'libsingularity_monitor_widget.so', '@OUTPUT@'],
    build_by_default: true,
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
elif not get_option('legacy_vala')
  install_data(foundation_widget,
    rename: 'libsingularity-monitor-widget.so',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
endif

install_data('widget/dev.sinty.monitor.system-stats.widget',
  install_dir: get_option('datadir') / 'singularity' / 'widgets'
)

service_conf = configuration_data()

service_conf.set('bindir', get_option('prefix') / get_option('bindir'))

configure_file(
  input: 'data/dev.sinty.monitor.service.in',
  output: 'dev.sinty.monitor.service',
  configuration: service_conf,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_data('data/dev.sinty.monitor.search-provider.ini',
  rename: 'dev.sinty.monitor.ini',
  install_dir: get_option('datadir') / 'singularity' / 'search-providers'
)

install_data('data/dev.sinty.monitor.desktop',
  install_dir: get_option('datadir') / 'applications'
)

install_data('data/dev.sinty.monitor.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)

install_data('data/dev.sinty.monitor.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)

install_data('data/icons/dev.sinty.monitor.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))

if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.monitor.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
