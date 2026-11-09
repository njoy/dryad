#ifndef NJOY_FORMAT_ENDF_READ_CREATEENERGYDISTRIBUTIONS
#define NJOY_FORMAT_ENDF_READ_CREATEENERGYDISTRIBUTIONS

// system includes
#include <variant>

// other includes
#include "njoy/dryad/MultiEnergyDistributions.hpp"
#include "njoy/format/endf/read/createTabulatedEnergyDistributions.hpp"
#include "tools/overload.hpp"
#include "ENDFtk/section/5.hpp"

namespace njoy {
namespace format {
namespace endf {
namespace read {

  /**
   *  @brief Create energy distribution data from a parsed ENDF MF4 section
   *
   *  @param[in] section     the MF4 section
   *  @param[in] normalise   the flag to indicate whether or not the distributions
   *                         need to be normalised
   *  @param[in] curate      the flag to indicate whether or not tabulated data
   *                         need to be curated
   */
  inline auto
  createEnergyDistributions( const ENDFtk::section::Type< 5 >& section,
                             bool normalise,
                             bool curate ) {

    using TabulatedSpectrum = ENDFtk::section::Type< 5 >::TabulatedSpectrum;

    using EnergyDistributions = std::variant< dryad::MultiEnergyDistributions,
                                              dryad::TabulatedEnergyDistributions >;

    auto createDistributions = tools::overload{

      [&] ( const TabulatedSpectrum& distributions ) -> EnergyDistributions {

        return createTabulatedEnergyDistributions( distributions, normalise, curate );
      },
      [] ( const auto& distributions ) -> EnergyDistributions {

        throw std::runtime_error( "temporary, but should not be able to get here" );
      }
    };

    if ( section.numberPartialDistributions() > 1 ) {

        throw std::runtime_error( "temporary, but should not be able to get here" );
    }
    else {

      return std::visit( createDistributions, section.partialDistributions().front().distribution() );
    }
  }

} // read namespace
} // endf namespace
} // format namespace
} // njoy namespace

#endif
