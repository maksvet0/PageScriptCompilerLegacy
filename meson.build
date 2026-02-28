project(
    'PageScriptCompiler', 'cpp',
    version : '0.0.1',
    default_options : ['warning_level=0', 'cpp_std=c++26']
)

src = [
    'src/Main.cpp',
    'src/lexer/Cursor.cpp',
    'src/lexer/process/FTokenizeLiterals.cpp',
    'src/lexer/FRouter.cpp',
    'src/parser/Cursor.cpp',
    'src/parser/FRouter.cpp',
    'src/parser/process/FParseFunctions.cpp',
    'src/parser/process/FParseModifiers.cpp',
    'src/parser/process/FParseVariables.cpp',
    'src/parser/process/FParseOther.cpp',
    'src/resolver/FResolver.cpp',
    'src/frontend/FToString.cpp',
    'src/code_generation/Generator.cpp',
    'src/code_generation/systems_interfaces_manager/FLoad.cpp',
    'src/encoders_manager/FLoad.cpp',
    'src/packer/FPacker.cpp'
]

cpp = meson.get_compiler('cpp')
dl_dep = []
if host_machine.system() != 'windows'
    dl_dep = cpp.find_library('dl', required : false)
endif

deps = declare_dependency(
    dependencies : [
        dependency('boost', modules : ['system', 'filesystem']),
        dl_dep
    ]
)


PageScriptCompiler = executable(
    'PageScriptCompiler',
    src,
    install: true,
    dependencies: deps
)