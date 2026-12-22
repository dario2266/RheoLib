# ---------------------------------------------------------------------------
# constitutiveEquations
# ---------------------------------------------------------------------------
set(BASE_PLAT "/dsk5/dsk5/numericplatform_v0.0.1")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
set(CONSTITUTIVE_SOURCES
    constitutiveModel/constitutiveModel.C

    constitutiveEqs/constitutiveEq.C
    constitutiveEqs/newConstitutiveEq.C
    constitutiveEqs/Oldroyd_B.C
    constitutiveEqs/Oldroyd_BLog.C
    constitutiveEqs/Oldroyd_BSqrt.C
    constitutiveEqs/Oldroyd_BRootk.C
    constitutiveEqs/Newtonian.C
    constitutiveEqs/HerschelBulkley.C
)

add_library(constitutiveEquations SHARED ${CONSTITUTIVE_SOURCES})

set_target_properties(constitutiveEquations PROPERTIES
    OUTPUT_NAME "constitutiveEquations"
)

target_compile_definitions(constitutiveEquations PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)


target_include_directories(constitutiveEquations
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/constitutiveEqs
        ${CMAKE_CURRENT_SOURCE_DIR}/constitutiveEqs/constitutiveEqs
        ${CMAKE_CURRENT_SOURCE_DIR}/constitutiveModel
        
        ${CMAKE_CURRENT_SOURCE_DIR}/../fvmb/operators
        ${CMAKE_CURRENT_SOURCE_DIR}/../sparseMatrixSolvers
        ${CMAKE_CURRENT_SOURCE_DIR}/../thermo/thermoFunctions
        
        #openfoam
        ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
           ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude
)

target_link_libraries(constitutiveEquations
    PUBLIC
        sparseMatrixSolvers
        fvmb
        thermoRheoTool
    PRIVATE
        finiteVolume
        meshTools
        Eigen3::Eigen
        PETSc::PETSc
        MPI::MPI_CXX
)
