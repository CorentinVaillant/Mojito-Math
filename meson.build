project(
    'Mojito Math',
    'cpp',
    default_options: [
        'cpp_std=c++20',
        'buildtype=debugoptimized',
        'b_ndebug=if-release',
    ],
    version: '0.1',
    meson_version: '>=1.1'
)

deps = [
    dependency('mjt_utils'),
]

incdir = [
    include_directories('includes'),
]

srcs = []

cpp_args = []
link_args = []
buildtype = get_option('buildtype')

if buildtype == 'debug'
    cpp_args += ['-DDEBUG_MODE', '-g3', '-O0']
elif buildtype == 'release'
    cpp_args += ['-DRELEASE_MODE', '-DNEBUG']
elif buildtype == 'debugoptimized'
    cpp_args += ['-DDEBUG_MODE']
endif

if get_option('profiler')
    cpp_args += ['-pg', '-fno-pie', '-fno-omit-frame-pointer']
    link_args += ['-pg', '-no-pie']
endif

mjt_math_dep = declare_dependency(
    include_directories: incdir,
)

meson.override_dependency('mjt_math', mjt_math_dep)

tests = {
    'matrix_test': ['matrix_test', 'tests/matrix_test.cpp', [], false],
    'quaternion_test': ['quaternion_test', 'tests/quaternion_test.cpp', [], false],
    'transform_test': ['transform_test', 'tests/transform_test.cpp', [], false],
    'vec_test': ['vec_test', 'tests/vec_test.cpp', [], false],
    'interval_test': ['interval_test', 'tests/interval_test.cpp', [], false],
}

foreach name, exe : tests
    test(
        name,
        executable(
            exe[0],
            exe[1],
            dependencies: [mjt_math_dep] + deps,
            cpp_args: cpp_args,
            link_args: link_args,
        ),
        args: exe[2],
        should_fail: exe[3],
    )

endforeach