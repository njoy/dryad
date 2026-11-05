// system includes
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// local includes
#include "dryad/definitions.hpp"
#include "njoy/constants.hpp"
#include "njoy/dryad/weight/ConstantWeightFunction.hpp"

// namespace aliases
namespace python = pybind11;

namespace dryad {
namespace weight {

void wrapConstantWeightFunction( python::module& module ) {

  // type aliases
  using Component = njoy::dryad::weight::ConstantWeightFunction;

  // wrap views created by this component

  // create the component
  python::class_< Component > component(

    module,
    "ConstantWeightFunction",
    "A weight function w(x) = c\n\n"
    "Numerical integration using adaptive Gauss-Lobatto is used for panels\n"
    "with Coulomb penetrability interpolation. Because we use adaptive Gauss-Lobatto,\n"
    "the relative tolerance given (default of 1e-8) is the targeted relative tolerance.\n"
    "In practice the real error can be far smaller.\n\n"
    "Parameters\n"
    "----------\n"
    "    constant : float\n"
    "        the constant value of the weight function\n"
    "    tolerance : float, default 1e-8\n"
    "        the targeted numerical integration tolerance"
  );

  // wrap the component
  component
  .def(

    python::init< double, double >(),
    python::arg( "constant" ) = 1.,
    python::arg( "tolerance" ) = 1e-8,
    "Initialise the constant weight function"
  )
  .def_property_readonly(

    "constant",
    python::overload_cast<>( &Component::constant, python::const_ ),
    "The constant value"
  )
  .def_property_readonly(

    "tolerance",
    python::overload_cast<>( &Component::tolerance, python::const_ ),
    "The targeted numerical integration tolerance"
  )
  .def(

    "__call__",
    [] ( const Component& self, double x ) -> decltype(auto)
       { return self( x ); },
    python::arg( "x" ),
    "Evaluate the weight function for a value of x\n\n"
    "Parameters\n"
    "----------\n"
    "    x : float\n"
    "        the value to be evaluated"
  )
  .def(

    "integral",
    [] ( const Component& self, double a, double b ) -> decltype(auto)
       { return self.integral( a, b ); },
    python::arg( "a" ),
    python::arg( "b" ),
    "Calculate the integral of the weight function over a panel\n\n"
    "Parameters\n"
    "----------\n"
    "    a : float\n"
    "        the lower boundary\n"
    "    b : float\n"
    "        the upper boundary"
  );
}

} // weight namespace
} // dryad namespace
