// system includes
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// local includes

// namespace aliases
namespace python = pybind11;

namespace dryad {
namespace weight {

  // declarations - identifiers
  void wrapConstantWeightFunction( python::module& );
  void wrapMeanWeightFunction( python::module& );
}

void wrapWeight( python::module& module ) {

  // create the submodule
  python::module submodule = module.def_submodule(

    "weight",
    "Weight functions"
  );

  weight::wrapConstantWeightFunction( submodule );
  weight::wrapMeanWeightFunction( submodule );
}

} // dryad namespace
