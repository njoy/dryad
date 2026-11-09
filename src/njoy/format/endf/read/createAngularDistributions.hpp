#ifndef NJOY_FORMAT_ENDF_READ_CREATEANGULARDISTRIBUTIONS
#define NJOY_FORMAT_ENDF_READ_CREATEANGULARDISTRIBUTIONS

// system includes
#include <variant>

// other includes
#include "njoy/dryad/IsotropicAngularDistributions.hpp"
#include "njoy/format/endf/read/createLegendreAngularDistributions.hpp"
#include "njoy/format/endf/read/createTabulatedAngularDistributions.hpp"
#include "njoy/format/endf/read/createMixedAngularDistributions.hpp"
#include "njoy/format/endf/read/createTabulatedEnergyDistributions.hpp"
#include "tools/overload.hpp"
#include "ENDFtk/section/4.hpp"

namespace njoy {
namespace format {
namespace endf {
namespace read {

  /**
   *  @brief Create a angular distribution data from a parsed ENDF MF4 section
   *
   *  @param[in] section     the MF4 section
   *  @param[in] normalise   the flag to indicate whether or not the distributions
   *                         need to be normalised
   *  @param[in] curate      the flag to indicate whether or not tabulated data
   *                         need to be curated
   */
  inline auto
  createAngularDistributions( const ENDFtk::section::Type< 4 >& section,
                              bool normalise,
                              bool curate ) {

    using Isotropic = ENDFtk::section::Type< 4 >::Isotropic;
    using LegendreDistributions = ENDFtk::section::Type< 4 >::LegendreDistributions;
    using TabulatedDistributions = ENDFtk::section::Type< 4 >::TabulatedDistributions;
    using MixedDistributions = ENDFtk::section::Type< 4 >::MixedDistributions;

    using AngularDistributions = std::variant< dryad::IsotropicAngularDistributions,
                                               dryad::LegendreAngularDistributions,
                                               dryad::TabulatedAngularDistributions,
                                               dryad::MixedAngularDistributions >;

    auto createDistributions = tools::overload{

      [&] ( const Isotropic& ) -> AngularDistributions {

        return dryad::IsotropicAngularDistributions();
      },
      [&] ( const LegendreDistributions& distributions ) -> AngularDistributions {

        return createLegendreAngularDistributions( distributions, normalise, curate );
      },
      [&] ( const TabulatedDistributions& distributions ) -> AngularDistributions {

        return createTabulatedAngularDistributions( distributions, normalise, curate );
      },
      [&] ( const MixedDistributions& distributions ) -> AngularDistributions {

        return createMixedAngularDistributions( distributions, normalise, curate );
      }
    };

    return std::visit( createDistributions, section.distributions() );
  }

} // read namespace
} // endf namespace
} // format namespace
} // njoy namespace

#endif
