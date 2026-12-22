cmake_minimum_required(VERSION 3.16)




project(blockSparseMatrixSolversProject LANGUAGES CXX)

add_compile_definitions(OPENFOAMESI=1)


set(FOAM_LIBBIN "" CACHE PATH "OpenFOAM core library directory (echo \$FOAM_LIBBIN)")
# ---------------------------------------------------------------------------
# Global build settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Default build type (ccmake users can switch to Debug/RelWithDebInfo)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

#  lib.so -> ../lib where lib goes Central output directory for all .so files ============
# Central output directory for all .so files
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/../lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
#  lib.so -> ../lib  ========================

# ---------------------------------------------------------------------------
# Cached variables: paths that wmake previously got from the OpenFOAM env
# ---------------------------------------------------------------------------
set(LIB_SRC "" CACHE PATH "OpenFOAM LIB_SRC (e.g. $FOAM_SRC)")
set(FOAM_USER_LIBBIN "" CACHE PATH "OpenFOAM user library output directory")
set(EIGEN_RHEO "" CACHE PATH "Eigen include directory")
set(PETSC_DIR "" CACHE PATH "PETSc root directory")
set(PETSC_ARCH "" CACHE STRING "PETSc architecture (may be empty)")

if(NOT LIB_SRC)
    message(FATAL_ERROR "LIB_SRC is not set. Configure it via ccmake.")
endif()
if(NOT PETSC_DIR)
    message(FATAL_ERROR "PETSC_DIR is not set. Configure it via ccmake.")
endif()

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
find_package(MPI REQUIRED)

# PETSc: prefer the official module; fall back to manual paths
# ---------------------------------------------------------------------------
# PETSc: always build from explicit paths set in ccmake (ignore any
# system-installed CMake config that may point to a stale build tree)
# ---------------------------------------------------------------------------
set(PETSC_DIR  "" CACHE PATH   "PETSc root directory (from echo $PETSC_DIR)")
set(PETSC_ARCH "" CACHE STRING "PETSc architecture (may be empty)")

if(NOT PETSC_DIR)
    message(FATAL_ERROR "PETSC_DIR is not set. Configure it via ccmake.")
endif()

# Build the include list explicitly; drop empty entries so no bogus path leaks in
set(_petsc_inc_dirs)
foreach(_d "${PETSC_DIR}/${PETSC_ARCH}/include" "${PETSC_DIR}/include")
    if(EXISTS "${_d}")
        list(APPEND _petsc_inc_dirs "${_d}")
    else()
        message(STATUS "Skipping non-existent PETSc include dir: ${_d}")
    endif()
endforeach()

if(NOT _petsc_inc_dirs)
    message(FATAL_ERROR
        "No valid PETSc include directory found under PETSC_DIR=${PETSC_DIR} "
        "(PETSC_ARCH=${PETSC_ARCH}). Check the values in ccmake.")
endif()

# Locate libpetsc.so and libHYPRE.so explicitly
find_library(PETSC_LIB_petsc NAMES petsc
    PATHS "${PETSC_DIR}/${PETSC_ARCH}/lib" "${PETSC_DIR}/lib"
    NO_DEFAULT_PATH)
find_library(PETSC_LIB_hypre NAMES HYPRE
    PATHS "${PETSC_DIR}/${PETSC_ARCH}/lib" "${PETSC_DIR}/lib"
    NO_DEFAULT_PATH)

if(NOT PETSC_LIB_petsc)
    message(FATAL_ERROR "libpetsc not found under PETSC_DIR=${PETSC_DIR}")
endif()

set(_petsc_libs "${PETSC_LIB_petsc}")
if(PETSC_LIB_hypre)
    list(APPEND _petsc_libs "${PETSC_LIB_hypre}")
endif()

add_library(PETSc::PETSc INTERFACE IMPORTED)
set_target_properties(PETSc::PETSc PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${_petsc_inc_dirs}"
    INTERFACE_LINK_LIBRARIES      "${_petsc_libs}"
)

message(STATUS "PETSc includes: ${_petsc_inc_dirs}")
message(STATUS "PETSc libs:     ${_petsc_libs}")




# Eigen (header-only)
add_library(Eigen3::Eigen INTERFACE IMPORTED)
set_target_properties(Eigen3::Eigen PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${EIGEN_RHEO}"
)

# OpenFOAM libraries: wrap them as imported targets so subdirs stay clean
add_library(finiteVolume SHARED IMPORTED)
set_target_properties(finiteVolume PROPERTIES
    IMPORTED_LOCATION "${FOAM_LIBBIN}/libfiniteVolume.so"
    INTERFACE_INCLUDE_DIRECTORIES "${LIB_SRC}/finiteVolume/lnInclude"
)
add_library(meshTools SHARED IMPORTED)
set_target_properties(meshTools PROPERTIES
    IMPORTED_LOCATION "${FOAM_LIBBIN}/libmeshTools.so"
    INTERFACE_INCLUDE_DIRECTORIES "${LIB_SRC}/meshTools/lnInclude"
)
add_library(radiationModels SHARED IMPORTED)
set_target_properties(radiationModels PROPERTIES
    IMPORTED_LOCATION             "${FOAM_LIBBIN}/libradiationModels.so"
    INTERFACE_INCLUDE_DIRECTORIES "${LIB_SRC}/thermophysicalModels/radiation/lnInclude"
)
add_library(OpenFOAM SHARED IMPORTED)
set_target_properties(OpenFOAM PROPERTIES
    IMPORTED_LOCATION             "${FOAM_LIBBIN}/libOpenFOAM.so"
    INTERFACE_INCLUDE_DIRECTORIES "${LIB_SRC}/OpenFOAM/lnInclude"
)

include_directories(
    ${LIB_SRC}/OpenFOAM/lnInclude
    ${LIB_SRC}/finiteVolume/lnInclude
    ${LIB_SRC}/meshTools/lnInclude
    ${LIB_SRC}/thermophysicalModels/radiation/lnInclude
    ${LIB_SRC}/OSspecific/POSIX/lnInclude
)
# ---------------------------------------------------------------------------
# Subdirectories (add future libraries here, one line each)
# ---------------------------------------------------------------------------
add_subdirectory(src/fvmb)
add_subdirectory(src/sparseMatrixSolvers)
add_subdirectory(src/thermo)
add_subdirectory(src/gaussDefCmpwConvectionScheme)
add_subdirectory(src/constitutiveEquations)
add_subdirectory(src/boundaryConditions)     # <-- new
add_subdirectory(src/postProcessing)
# add_subdirectory(apps/rheoFoam)

