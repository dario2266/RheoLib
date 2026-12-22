/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2018 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://gnu.org>.

\*---------------------------------------------------------------------------*/

#include "twoSymmGrad.H"
#include "wedgeFvPatch.H"

namespace Foam
{

namespace fvmb
{

tmp< LMatrix<tensor> > twoSymmGrad
(
    const dimensionedScalar c,
    const GeometricField<vector, fvPatchField, volMesh>& vf
)
{
    return twoSymmGrad(c.value(), vf);
}

tmp< LMatrix<tensor> > twoSymmGrad
(
    const scalar c,
    const GeometricField<vector, fvPatchField, volMesh>& vf
)
{
    volScalarField cVolField
    (
        IOobject
        (
            "c",
            vf.time().constant(),
            vf.mesh(),
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            false
        ),
        vf.mesh(),
        dimensionedScalar("cs", dimless, c)
    );

    return twoSymmGrad(cVolField, vf);
}

tmp< LMatrix<tensor> > twoSymmGrad
(
    const tmp<GeometricField<scalar, fvPatchField, volMesh>>& tcsf,
    const GeometricField<vector, fvPatchField, volMesh>& vf
)
{
    tmp< LMatrix<tensor> > tfvm = twoSymmGrad(tcsf(), vf);
    tcsf.clear();
    return tfvm;
}

tmp< LMatrix<tensor> > twoSymmGrad
(
    const GeometricField<scalar, fvPatchField, volMesh>& c,
    const GeometricField<vector, fvPatchField, volMesh>& vf
)
{
    const fvMesh& mesh = vf.mesh();

    tmp< LMatrix<tensor> > tfvm
    (
        LMatrix<tensor>::New(mesh)
    );
    LMatrix<tensor>& fvm = tfvm.ref();

    tensorField& upper = fvm.upper();
    tensorField& lower = fvm.lower();
    tensorField& diag = fvm.diag();
    List<labelList>& rel = fvm.rowColList();

    const labelUList& own = mesh.owner();
    const labelUList& neig = mesh.neighbour();
    vectorField Sf(mesh.faceAreas());

    surfaceScalarField weights = vf.mesh().surfaceInterpolation::weights();

    forAll(own, facei)
    {
        scalar w = weights[facei];

        vector SfOwn = Sf[facei] * c[own[facei]];
        tensor wo
        (
            2.0*SfOwn.x(), SfOwn.y(),     SfOwn.z(),
            SfOwn.x(),     2.0*SfOwn.y(), SfOwn.z(),
            SfOwn.x(),     SfOwn.y(),     2.0*SfOwn.z()
        );
        wo *= w;

        vector SfNei = Sf[facei] * c[neig[facei]];
        tensor wn
        (
            2.0*SfNei.x(), SfNei.y(),     SfNei.z(),
            SfNei.x(),     2.0*SfNei.y(), SfNei.z(),
            SfNei.x(),     SfNei.y(),     2.0*SfNei.z()
        );
        wn *= (1.0 - w);

        diag[own[facei]] += wo;
        upper[facei] = wn;

        diag[neig[facei]] -= wn;
        lower[facei] = -wo;
    }

    forAll(vf.boundaryField(), patchi)
    {
        const fvPatchField<vector>& pvf = vf.boundaryField()[patchi];
        const fvsPatchField<scalar>& bw = weights.boundaryField()[patchi];
        const vectorField& Sfb = vf.mesh().Sf().boundaryField()[patchi];
        const scalarField cpI(c.boundaryField()[patchi].patchInternalField());
        tensorField& internalCoeffsFvm(fvm.internalCoeffs()[patchi]);
        tensorField& boundaryCoeffsFvm(fvm.boundaryCoeffs()[patchi]);

        if (isA<wedgeFvPatch>(pvf.patch()))
        {
            const tensor& T = refCast<const wedgeFvPatch>(pvf.patch()).cellT();

            forAll(pvf, facei)
            {
                const vector Sf = Sfb[facei] * cpI[facei];

                internalCoeffsFvm[facei] = tensor
                (
                    2.0*Sf.x()*T.xx(),          Sf.x()*T.yy() + Sf.y()*T.xy(), Sf.x()*T.zz() + Sf.z()*T.xz(),
                    Sf.x()*T.yx() + Sf.y()*T.xx(), 2.0*Sf.y()*T.yy(),          Sf.y()*T.zz() + Sf.z()*T.yz(),
                    Sf.x()*T.zx() + Sf.z()*T.xx(), Sf.y()*T.zy() + Sf.z()*T.yy(), 2.0*Sf.z()*T.zz()
                );
                boundaryCoeffsFvm[facei] = tensor::zero;
            }
        }
        else if (pvf.coupled())
        {
            forAll(pvf, facei)
            {
                vector Sfcf = Sfb[facei] * cpI[facei];
                tensor SfbTensor
                (
                    2.0*Sfcf.x(), Sfcf.y(),     Sfcf.z(),
                    Sfcf.x(),     2.0*Sfcf.y(), Sfcf.z(),
                    Sfcf.x(),     Sfcf.y(),     2.0*Sfcf.z()
                );

                internalCoeffsFvm[facei] = bw[facei] * SfbTensor;
                boundaryCoeffsFvm[facei] = -(1.0 - bw[facei]) * SfbTensor;
            }
        }
        else
        {
            const vectorField internalCoeffs(pvf.valueInternalCoeffs(bw));
            const vectorField boundaryCoeffs(pvf.valueBoundaryCoeffs(bw));

            forAll(pvf, facei)
            {
                vector Sfcf = Sfb[facei] * cpI[facei];
                tensor SfbTensor
                (
                    2.0*Sfcf.x(), Sfcf.y(),     Sfcf.z(),
                    Sfcf.x(),     2.0*Sfcf.y(), Sfcf.z(),
                    Sfcf.x(),     Sfcf.y(),     2.0*Sfcf.z()
                );

                tensor iC(internalCoeffs[facei], internalCoeffs[facei], internalCoeffs[facei]);
                tensor bC(boundaryCoeffs[facei], boundaryCoeffs[facei], boundaryCoeffs[facei]);

                internalCoeffsFvm[facei] = cmptMultiply(SfbTensor, iC);
                boundaryCoeffsFvm[facei] = cmptMultiply(-SfbTensor, bC);
            }
        }
    }

    //-- Tensor
    typename pTraits<symmTensor>::labelType validComponentsT
    (
        mesh.template validComponents<symmTensor>()
    );

    int i = 0;
    labelList cT(6, -1);
    forAll(cT, cmpt)
    {
        if (component(validComponentsT, cmpt) == -1) continue;
        cT[cmpt] = i;
        i++;
    }

    //-- Vector
    typename pTraits<vector>::labelType validComponentsV
    (
        mesh.template validComponents<vector>()
    );

    i = 0;
    labelList cV(3, -1);
    forAll(cV, cmpt)
    {
        if (component(validComponentsV, cmpt) == -1) continue;
        cV[cmpt] = i;
        i++;
    }

    // Fill the row-col-cmpt list
    List<labelList> VT({
        {cT[0], cV[0]}, {cT[1], cV[1]}, {cT[2], cV[2]},
        {cT[1], cV[0]}, {cT[3], cV[1]}, {cT[4], cV[2]},
        {cT[2], cV[0]}, {cT[4], cV[1]}, {cT[5], cV[2]}
    });

    forAll(VT, idx)
    {
        if (VT[idx][0] == -1 || VT[idx][1] == -1) continue;
        rel.append({VT[idx][0], VT[idx][1], idx});
    }

    return tfvm;
}

} // namespace fvmb
} // namespace Foam
