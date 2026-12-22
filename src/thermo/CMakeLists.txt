# ---------------------------------------------------------------------------
# thermoRheoTool
# ---------------------------------------------------------------------------
set(BASE_PLAT "/dsk5/dsk5/numericplatform_v0.0.1")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
set(THERMO_SOURCES
    thermoFunctions/thermoFunction.C
    thermoFunctions/newThermoFunction.C
    thermoFunctions/Constant.C
    thermoFunctions/Arrhenius.C
    thermoFunctions/ArrheniusModified.C
    thermoFunctions/WLF.C
    thermoFunctions/VFT.C
    # fluid
    thermoModels/fluidThermo/fluidThermoModel.C
    thermoModels/fluidThermo/newFluidThermoModel.C
    thermoModels/fluidThermo/boussinesq.C
    thermoModels/fluidThermo/frozenTemperature.C
    # solid
    thermoModels/solidThermo/solidThermoModel.C
    thermoModels/solidThermo/newSolidThermoModel.C
    thermoModels/solidThermo/isotropic.C
    # mixture
    thermoModels/fluidThermoMixture/fluidThermoMixtureModel.C
    thermoModels/fluidThermoMixture/newFluidThermoMixtureModel.C
    thermoModels/fluidThermoMixture/isotropicMixture.C
    thermoModels/fluidThermoMixture/frozenTemperatureMixture.C
)

add_library(thermoRheoTool SHARED ${THERMO_SOURCES})

set_target_properties(thermoRheoTool PROPERTIES
    OUTPUT_NAME "thermoRheoTool"
)

target_compile_definitions(thermoRheoTool PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)

target_include_directories(thermoRheoTool
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../sparseMatrixSolvers/
        ${CMAKE_CURRENT_SOURCE_DIR}/../sparseMatrixSolvers/coupled/
        ${CMAKE_CURRENT_SOURCE_DIR}/../sparseMatrixSolvers/segregated/
       
        ${CMAKE_CURRENT_SOURCE_DIR}/../fvmb/
    PRIVATE
          ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
          ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude
          ${BASE_PLAT}/PLAT_CODES/openfoam/src/thermophysicalModels/radiation/lnInclude/
)

target_link_libraries(thermoRheoTool
    PUBLIC
        sparseMatrixSolvers
        fvmb
    PRIVATE
        finiteVolume
        meshTools
        radiationModels
        PETSc::PETSc
        MPI::MPI_CXX
)
