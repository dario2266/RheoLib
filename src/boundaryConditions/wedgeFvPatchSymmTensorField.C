#include "wedgeFvPatchFields.H"
#include "addToRunTimeSelectionTable.H"
#include "volFields.H"

namespace Foam
{
    makeTemplatePatchTypeField(symmTensor, wedge);
}
