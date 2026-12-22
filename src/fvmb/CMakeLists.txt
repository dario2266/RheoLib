# ---------------------------------------------------------------------------
# fvmb: block-matrix utilities library
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BASE_PLAT "/dsk5/dsk5/numericplatform_v0.0.1")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
set(FVMB_SOURCES
    LMatrixs.C
    operators/blockOperators.C
)

add_library(fvmb SHARED ${FVMB_SOURCES})

set_target_properties(fvmb PROPERTIES
    OUTPUT_NAME "fvmb"
)

target_compile_definitions(fvmb PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)
target_include_directories(fvmb PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/operators
     ${CMAKE_CURRENT_SOURCE_DIR}/segregated
     ${CMAKE_CURRENT_SOURCE_DIR}/segregated/hypreSolver/
     ${CMAKE_CURRENT_SOURCE_DIR}/segregated/hypreSolver/solvers/
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/hypreSolver/preconditioners/
     ${CMAKE_CURRENT_SOURCE_DIR}/segregated/eigenSolver/
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/eigenSolver/solvers/
    ${CMAKE_CURRENT_SOURCE_DIR}/coupled
    ${CMAKE_CURRENT_SOURCE_DIR}/coupled/BCs
    ${CMAKE_CURRENT_SOURCE_DIR}/../fvmb/lnInclude
    
    
    
      ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
    ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude
)

target_link_libraries(fvmb
     PRIVATE
        finiteVolume
        meshTools
        MPI::MPI_CXX
        
)
