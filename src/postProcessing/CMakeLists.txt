# ---------------------------------------------------------------------------
# postProcessingRheoTool (libpostProcessingRheoTool)
# ---------------------------------------------------------------------------
set(BASE_PLAT "/home/dario/numericplatform")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
set(POSTPROC_SOURCES
    ppUtil.C
    calcWSS.C
    none.C
    ppUtilInterface.C
)

add_library(postProcessingRheoTool SHARED ${POSTPROC_SOURCES})

set_target_properties(postProcessingRheoTool PROPERTIES
    OUTPUT_NAME "postProcessingRheoTool"
)

target_compile_definitions(postProcessingRheoTool PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)

target_include_directories(postProcessingRheoTool
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/
           ${CMAKE_CURRENT_SOURCE_DIR}/../constitutiveEquations/constitutiveEqs
              ${CMAKE_CURRENT_SOURCE_DIR}/../constitutiveEquations
          ${CMAKE_CURRENT_SOURCE_DIR}/../constitutiveEquations/constitutiveModel/
    PRIVATE
       
    
    #opnefoam lib
        ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
           ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude  
        
        
)

target_link_libraries(postProcessingRheoTool
    PUBLIC
        constitutiveEquations
        thermoRheoTool
    PRIVATE
        OpenFOAM
        finiteVolume
        meshTools
)
