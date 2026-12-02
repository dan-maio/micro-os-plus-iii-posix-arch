# -----------------------------------------------------------------------------
# DO NOT EDIT! Automatically generated from template file:
# xcdl-package.jsonc
#
# This file is part of the µOS++ project (https://micro-os-plus.github.io/).
# Copyright (c) 2022-2026 Liviu Ionescu. All rights reserved.
#
# Permission to use, copy, modify, and/or distribute this software for any
# purpose is hereby granted, under the terms of the MIT license.
#
# If a copy of the license was not distributed with this file, it can be
# obtained from https://opensource.org/licenses/mit.
#
# -----------------------------------------------------------------------------

# This file is intended to be used by applications via:
#
# `subdir('xpacks/@micro-os-plus/micro-os-plus-iii-posix-arch')`
#
# This creates dependencies that can be linked to a target with:
#
# `dependencies: [micro_os_plus_iii_devices_hostfile_sd_dependency],`
# `dependencies: [micro_os_plus_iii_posix_arch_dependency],`

# Note: the Meson configuration is provided only as a proof of concept;
# for production it might need some refinements.

# -----------------------------------------------------------------------------

# A source code library with the µOS++ POSIX synthetic port.
message('Processing xpm package @micro-os-plus/micro-os-plus-iii-posix-arch...')

# -----------------------------------------------------------------------------

# Meson's DSL does not provide introspection methods on dependency objects
# to retrieve their properties after creation. The `_local_*` variables
# therefore serve a dual purpose: populating the dependency object and
# iterating over its components for the `message()` calls at the end.

_local_compile_args = [] # Common C/C++ args.
_local_compile_c_args = [] # C only args.
_local_compile_cpp_args = [] # C++ only args.
_local_include_directories = []
_local_sources = []
_local_compile_definitions = []
_local_dependencies = []
_local_link_args = []
_local_link_with = []

_local_include_directories += [
  'drivers/include',
  'soc/native/include',
]

_local_sources += [
  'soc/native/src/sd_hostfile.cpp',
]

_local_compile_definitions += [
  '-DSD_BACKEND_HOSTFILE',
]

# https://mesonbuild.com/Reference-manual_functions.html#declare_dependency
micro_os_plus_iii_devices_hostfile_sd_dependency = declare_dependency(
  include_directories: include_directories(_local_include_directories),
  compile_args: _local_compile_args,
  sources: files(_local_sources),
  dependencies: _local_dependencies,
  link_args: _local_link_args,
  link_with: _local_link_with,
)

# Meson dependencies cannot differentiate between C and C++ compile args;
# they are therefore exposed as separate variables alongside the dependency.
micro_os_plus_iii_devices_hostfile_sd_dependency_compile_c_args = _local_compile_c_args
micro_os_plus_iii_devices_hostfile_sd_dependency_compile_cpp_args = _local_compile_cpp_args

foreach name : _local_include_directories
  message('+ -I ' + name)
endforeach
foreach name : _local_sources + _local_compile_definitions + _local_compile_args + _local_compile_c_args + _local_compile_cpp_args + _local_link_args
  message('+ ' + name)
endforeach
message('> micro_os_plus_iii_devices_hostfile_sd_dependency')

# -----------------------------------------------------------------------------
# Alias.

micro_os_plus::posix_arch_dependency = declare_dependency(
  include_directories: include_directories(_local_include_directories),
  compile_args: _local_compile_args,
  sources: files(_local_sources),
  dependencies: _local_dependencies,
  link_args: _local_link_args,
  link_with: _local_link_with,
)

# Meson dependencies cannot differentiate between C and C++ compile args;
# they are therefore exposed as separate variables alongside the dependency.
micro_os_plus::posix_arch_dependency_compile_c_args = _local_compile_c_args
micro_os_plus::posix_arch_dependency_compile_cpp_args = _local_compile_cpp_args

foreach name : _local_include_directories
  message('+ -I ' + name)
endforeach
foreach name : _local_sources + _local_compile_definitions + _local_compile_args + _local_compile_c_args + _local_compile_cpp_args + _local_link_args
  message('+ ' + name)
endforeach
message('> micro_os_plus::posix_arch_dependency')

# -----------------------------------------------------------------------------

_local_compile_args = [] # Common C/C++ args.
_local_compile_c_args = [] # C only args.
_local_compile_cpp_args = [] # C++ only args.
_local_include_directories = []
_local_sources = []
_local_compile_definitions = []
_local_dependencies = []
_local_link_args = []
_local_link_with = []

_local_include_directories += [
  'include',
]

_local_sources += [
  'src/rtos/os-core.cpp',
  'src/host_cpu.cpp',
  'src/exception_handler.cpp',
  'src/free-store.cpp',
  'src/diag/trace-posix.cpp',
  'src/board-contract.cpp',
]

_local_compile_definitions += [
  '-D_XOPEN_SOURCE=700',
  '-D_GNU_SOURCE',
]

# The dependencies are single objects; enclose them in brackets,
# to append them as elements of the list.
_local_dependencies += [
  micro_os_plus_iii_dependency,
  pthread_dependency,
  rt_dependency,
]

# The dependencies' C/C++ args are lists; add them without brackets,
# to concatenate their elements rather than nest the lists.
_local_compile_c_args += micro_os_plus_iii_dependency_compile_c_args
_local_compile_cpp_args += micro_os_plus_iii_dependency_compile_cpp_args
_local_compile_c_args += pthread_dependency_compile_c_args
_local_compile_cpp_args += pthread_dependency_compile_cpp_args
_local_compile_c_args += rt_dependency_compile_c_args
_local_compile_cpp_args += rt_dependency_compile_cpp_args

# https://mesonbuild.com/Reference-manual_functions.html#declare_dependency
micro_os_plus_iii_posix_arch_dependency = declare_dependency(
  include_directories: include_directories(_local_include_directories),
  compile_args: _local_compile_args,
  sources: files(_local_sources),
  dependencies: _local_dependencies,
  link_args: _local_link_args,
  link_with: _local_link_with,
)

# Meson dependencies cannot differentiate between C and C++ compile args;
# they are therefore exposed as separate variables alongside the dependency.
micro_os_plus_iii_posix_arch_dependency_compile_c_args = _local_compile_c_args
micro_os_plus_iii_posix_arch_dependency_compile_cpp_args = _local_compile_cpp_args

foreach name : _local_include_directories
  message('+ -I ' + name)
endforeach
foreach name : _local_sources + _local_compile_definitions + _local_compile_args + _local_compile_c_args + _local_compile_cpp_args + _local_link_args
  message('+ ' + name)
endforeach
message('> micro_os_plus_iii_posix_arch_dependency')

# -----------------------------------------------------------------------------
# Alias.

micro_os_plus::posix_arch_dependency = declare_dependency(
  include_directories: include_directories(_local_include_directories),
  compile_args: _local_compile_args,
  sources: files(_local_sources),
  dependencies: _local_dependencies,
  link_args: _local_link_args,
  link_with: _local_link_with,
)

# Meson dependencies cannot differentiate between C and C++ compile args;
# they are therefore exposed as separate variables alongside the dependency.
micro_os_plus::posix_arch_dependency_compile_c_args = _local_compile_c_args
micro_os_plus::posix_arch_dependency_compile_cpp_args = _local_compile_cpp_args

foreach name : _local_include_directories
  message('+ -I ' + name)
endforeach
foreach name : _local_sources + _local_compile_definitions + _local_compile_args + _local_compile_c_args + _local_compile_cpp_args + _local_link_args
  message('+ ' + name)
endforeach
message('> micro_os_plus::posix_arch_dependency')

# -----------------------------------------------------------------------------
