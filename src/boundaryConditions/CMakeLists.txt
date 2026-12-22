# ---------------------------------------------------------------------------
# boundaryConditions (libBCRheoTool)
# ---------------------------------------------------------------------------
set(BASE_PLAT "/dsk5/dsk5/numericplatform_v0.0.1")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
# source *.C in the libraries
set(BCRHEO_SOURCES
    linearExtrapolationFvPatchFields.C
    navierSlipFvPatchVectorField.C
    poiseuilleVelocityFvPatchVectorField.C
    heatFluxFvPatchScalarField.C              
    # inducedPotentialFvPatchScalarField.C      
    # slipSigmaDependentFvPatchVectorField.C
    # linearExtrapolationFvPatchField.C   never template
    # slipSmoluchowskiFvPatchVectorField.C
    linearExtrapolationFvPatchFields.C   
    # zeroIonicFluxFvPatchScalarField.C
    wedgeFvPatchSymmTensorField.C
)

add_library(BCRheoTool SHARED ${BCRHEO_SOURCES})

set_target_properties(BCRheoTool PROPERTIES
    OUTPUT_NAME "BCRheoTool"
)

target_compile_definitions(BCRheoTool PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)

target_include_directories(BCRheoTool
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../constitutiveEquations/
        ${CMAKE_CURRENT_SOURCE_DIR}/../constitutiveEquations/constitutiveEqs
        ${CMAKE_CURRENT_SOURCE_DIR}/../constitutiveEquations/constitutiveModel/
        # openfoam library
        ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
        ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude   
        
)

target_link_libraries(BCRheoTool
    PUBLIC
        constitutiveEquations
    PRIVATE
        OpenFOAM
        finiteVolume
        meshTools
)
