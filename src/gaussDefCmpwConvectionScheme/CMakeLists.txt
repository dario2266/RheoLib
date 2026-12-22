# ---------------------------------------------------------------------------
# gaussDefCmpwConvectionSchemes
# ---------------------------------------------------------------------------
set(BASE_PLAT "/dsk5/dsk5/numericplatform_v0.0.1")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
set(GAUSSDEF_SOURCES    gaussDefCmpwConvectionSchemes.C)

add_library(gaussDefCmpwConvectionSchemes SHARED ${GAUSSDEF_SOURCES})

set_target_properties(gaussDefCmpwConvectionSchemes PROPERTIES
    OUTPUT_NAME "gaussDefCmpwConvectionSchemes"
)

target_compile_definitions(gaussDefCmpwConvectionSchemes PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)

target_include_directories(gaussDefCmpwConvectionSchemes
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE
        ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
        ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude
)

target_link_libraries(gaussDefCmpwConvectionSchemes
    PRIVATE
        OpenFOAM
        finiteVolume
        meshTools
)
