# Sources (exactly what wmake compiles today; commented-out coupled/BCs files
# are intentionally left out — uncomment to enable them)

set(BASE_PLAT "/home/dario/numericplatform")
# set(BASE_PLAT "/home/ricky/software/numericplatform_v0.0.1")
set(SPARSE_SOURCES
    sparseSolverBase.C
    sparseMatrixSolvers.C

    segregated/sparseSolvers.C
    segregated/openFoamSolver/openFoamSolvers.C

    segregated/hypreSolver/hypreSolvers.C
    segregated/hypreSolver/solvers/HypreIJSolver.C
    segregated/hypreSolver/solvers/newHypreIJSolver.C
    segregated/hypreSolver/solvers/BiCGSTAB/hsBiCGSTAB.C
    segregated/hypreSolver/solvers/PCG/hsPCG.C
    segregated/hypreSolver/solvers/GMRES/hsGMRES.C
    segregated/hypreSolver/solvers/BoomerAMG/hsBoomerAMG.C

    segregated/hypreSolver/preconditioners/HypreIJPreconditioner.C
    segregated/hypreSolver/preconditioners/newHypreIJPreconditioner.C
    segregated/hypreSolver/preconditioners/none/none.C
    segregated/hypreSolver/preconditioners/Euclid/Euclid.C
    segregated/hypreSolver/preconditioners/BoomerAMG/hpBoomerAMG.C
    segregated/hypreSolver/preconditioners/ParaSails/ParaSails.C

    segregated/eigenSolver/eigenSolvers.C
    segregated/eigenSolver/solvers/EigenIterDirSolver.C
    segregated/eigenSolver/solvers/newEigenIterDirSolver.C
    segregated/eigenSolver/solvers/BiCGSTAB/eBiCGSTAB.C
    segregated/eigenSolver/solvers/GMRES/eGMRES.C
    segregated/eigenSolver/solvers/PCG/ePCG.C
    segregated/eigenSolver/solvers/SparseLU/eSparseLU.C

    segregated/petscSolver/petscSolvers.C

    coupled/coupledSolver.C
    coupled/BCs/coupledTFvPatchScalarField.C 
    coupled/BCs/regionCoupledOFFBEATLduInterface.C
    coupled/BCs/regionCoupledOFFBEATPointPatch.C
    coupled/BCs/regionCoupledBaseOFFBEAT.C
    coupled/BCs/regionCoupledBaseOFFBEATFvPatch.C
    coupled/BCs/regionCoupledOFFBEATPolyPatch.C
    coupled/BCs/regionCoupledOFFBEATFvPatch.C
    coupled/BCs/regionCoupledBaseOFFBEATGAMGInterface.C
    coupled/BCs/regionCoupledOFFBEATGAMGInterface.C
    coupled/BCs/regionCoupledOFFBEATGAMGInterfaceField.C
    
    
    
    
    coupled/BCs/regionCoupledAMIFvPatch.C
    coupled/BCs/regionCoupledAMIPointPatch.C
    coupled/BCs/regionCoupledAMIPolyPatch.C

)

add_library(sparseMatrixSolvers SHARED ${SPARSE_SOURCES}



)
target_include_directories(sparseMatrixSolvers PRIVATE

${BASE_PLAT}/PLAT_CODES/openfoam/src/meshTools/lnInclude
    ${BASE_PLAT}/PLAT_CODES/openfoam/src/finiteVolume/lnInclude
)



set_target_properties(sparseMatrixSolvers PROPERTIES
    OUTPUT_NAME "sparseMatrixSolvers"
)

target_compile_definitions(sparseMatrixSolvers PRIVATE
    WM_LABEL_SIZE=32
    WM_DP
    NoRepository
)




target_include_directories(sparseMatrixSolvers PRIVATE


    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/hypreSolver/
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/hypreSolver/solvers/
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/hypreSolver/preconditioners/
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/eigenSolver/
    ${CMAKE_CURRENT_SOURCE_DIR}/segregated/eigenSolver/solvers/
    ${CMAKE_CURRENT_SOURCE_DIR}/coupled
    ${CMAKE_CURRENT_SOURCE_DIR}/coupled/BCs
    ${CMAKE_CURRENT_SOURCE_DIR}/../fvmb/
    
      # --- Core OpenFOAM Include Directories ($LIB_SRC) ---
    ${BASE_PLAT}/PLAT_CODES/openfoam/src/OpenFOAM/lnInclude
    ${BASE_PLAT}/PLAT_CODES/openfoam/src/OSspecific/POSIX/lnInclude
)

target_link_libraries(sparseMatrixSolvers
    PUBLIC
        Eigen3::Eigen
        PETSc::PETSc
    PRIVATE
        finiteVolume
        meshTools
        MPI::MPI_CXX
)
