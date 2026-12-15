// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "njoy/format/endf/read/createEnergyDistributions.hpp"

// other includes
#include "ENDFtk/tree/fromFile.hpp"

// convenience typedefs
using namespace njoy::dryad;
using namespace njoy::format;

using EnergyDistributions = std::variant< MultiEnergyDistributions,
                                          TabulatedEnergyDistributions >;

void verifyNeutronMF5LF1Chunk( const EnergyDistributions&, bool );

SCENARIO( "createEnergyDistributions" ) {

  GIVEN( "ENDF MF5 single LF=1 distribution" ) {

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "n-003_Li_007.endf" );
    auto section = tape.materials().front().section( 5, 16 ).parse< 5 >();

    WHEN( "a single parsed MF5 LF = 1 is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createEnergyDistributions( section, false, true );
        auto chunk2 = endf::read::createEnergyDistributions( section, true, true );

        verifyNeutronMF5LF1Chunk( chunk1, false );
        verifyNeutronMF5LF1Chunk( chunk2, true );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO

void verifyNeutronMF5LF1Chunk( const EnergyDistributions& chunk, bool normalise ) {

  CHECK( true == std::holds_alternative< TabulatedEnergyDistributions >( chunk ) );
  decltype(auto) distributions = std::get< TabulatedEnergyDistributions >( chunk );

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation00 = normalise ? 1.               : 1.;
  double normalisation01 = normalise ? 0.9999958        : 1.;
  double normalisation08 = normalise ? 0.99999764476875 : 1.;
  double normalisation09 = normalise ? 0.99999821122625 : 1.;

  CHECK( 10 == distributions.numberPoints() );
  CHECK( 1 == distributions.numberRegions() );
  CHECK( 10 == distributions.grid().size() );
  CHECK( 10 == distributions.distributions().size() );
  CHECK( 1 == distributions.boundaries().size() );
  CHECK( 1 == distributions.interpolants().size() );
  CHECK_THAT( 8.29288e+6, WithinRel( distributions.grid()[0] ) );
  CHECK_THAT( 8.5e+6    , WithinRel( distributions.grid()[1] ) );
  CHECK_THAT( 1.8e+7    , WithinRel( distributions.grid()[8] ) );
  CHECK_THAT( 2e+7      , WithinRel( distributions.grid()[9] ) );
  CHECK(  3 == distributions.distributions()[0].pdf().energies().size() );
  CHECK(  3 == distributions.distributions()[0].pdf().values().size() );
  CHECK(  5 == distributions.distributions()[1].pdf().energies().size() );
  CHECK(  5 == distributions.distributions()[1].pdf().values().size() );
  CHECK( 55 == distributions.distributions()[8].pdf().energies().size() );
  CHECK( 55 == distributions.distributions()[8].pdf().values().size() );
  CHECK( 65 == distributions.distributions()[9].pdf().energies().size() );
  CHECK( 65 == distributions.distributions()[9].pdf().values().size() );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[0].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[0].pdf().energies()[1] ) );
  CHECK_THAT( 4e+5      , WithinRel( distributions.distributions()[0].pdf().energies()[2] ) );
  CHECK_THAT( 0.         / normalisation00, WithinRel( distributions.distributions()[0].pdf().values()[0] ) );
  CHECK_THAT( 5e-6       / normalisation00, WithinRel( distributions.distributions()[0].pdf().values()[1] ) );
  CHECK_THAT( 0.         / normalisation00, WithinRel( distributions.distributions()[0].pdf().values()[2] ) );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[1].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[1].pdf().energies()[1] ) );
  CHECK_THAT( 6e+5      , WithinRel( distributions.distributions()[1].pdf().energies()[3] ) );
  CHECK_THAT( 8e+5      , WithinRel( distributions.distributions()[1].pdf().energies()[4] ) );
  CHECK_THAT( 0.         / normalisation01, WithinRel( distributions.distributions()[1].pdf().values()[0] ) );
  CHECK_THAT( 3.3698e-6  / normalisation01, WithinRel( distributions.distributions()[1].pdf().values()[1] ) );
  CHECK_THAT( 8.8179e-8  / normalisation01, WithinRel( distributions.distributions()[1].pdf().values()[3] ) );
  CHECK_THAT( 0.         / normalisation01, WithinRel( distributions.distributions()[1].pdf().values()[4] ) );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[8].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[8].pdf().energies()[1] ) );
  CHECK_THAT( 1.06e+7   , WithinRel( distributions.distributions()[8].pdf().energies()[53] ) );
  CHECK_THAT( 1.07495e+7, WithinRel( distributions.distributions()[8].pdf().energies()[54] ) );
  CHECK_THAT( 0.         / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[0] ) );
  CHECK_THAT( 5.522e-8   / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[1] ) );
  CHECK_THAT( 7.8425e-11 / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[53] ) );
  CHECK_THAT( 0.         / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[54] ) );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[9].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[9].pdf().energies()[1] ) );
  CHECK_THAT( 1.26e+7   , WithinRel( distributions.distributions()[9].pdf().energies()[63] ) );
  CHECK_THAT( 1.27495e+7, WithinRel( distributions.distributions()[9].pdf().energies()[64] ) );
  CHECK_THAT( 0.         / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[0] ) );
  CHECK_THAT( 4.1818e-8  / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[1] ) );
  CHECK_THAT( 7.9595e-11 / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[63] ) );
  CHECK_THAT( 0.         / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[64] ) );
  CHECK(  3 == distributions.distributions()[0].cdf().energies().size() );
  CHECK(  3 == distributions.distributions()[0].cdf().values().size() );
  CHECK(  5 == distributions.distributions()[1].cdf().energies().size() );
  CHECK(  5 == distributions.distributions()[1].cdf().values().size() );
  CHECK( 55 == distributions.distributions()[8].cdf().energies().size() );
  CHECK( 55 == distributions.distributions()[8].cdf().values().size() );
  CHECK( 65 == distributions.distributions()[9].cdf().energies().size() );
  CHECK( 65 == distributions.distributions()[9].cdf().values().size() );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[0].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[0].cdf().energies()[1] ) );
  CHECK_THAT( 4e+5      , WithinRel( distributions.distributions()[0].cdf().energies()[2] ) );
  CHECK_THAT( 0.               / normalisation00, WithinRel( distributions.distributions()[0].cdf().values()[0] ) );
  CHECK_THAT( 0.5              / normalisation00, WithinRel( distributions.distributions()[0].cdf().values()[1] ) );
  CHECK_THAT( 1.               / normalisation00, WithinRel( distributions.distributions()[0].cdf().values()[2] ) );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[1].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[1].cdf().energies()[1] ) );
  CHECK_THAT( 6e+5      , WithinRel( distributions.distributions()[1].cdf().energies()[3] ) );
  CHECK_THAT( 8e+5      , WithinRel( distributions.distributions()[1].cdf().energies()[4] ) );
  CHECK_THAT( 0.               / normalisation01, WithinRel( distributions.distributions()[1].cdf().values()[0] ) );
  CHECK_THAT( 0.33698          / normalisation01, WithinRel( distributions.distributions()[1].cdf().values()[1] ) );
  CHECK_THAT( 0.9911779        / normalisation01, WithinRel( distributions.distributions()[1].cdf().values()[3] ) );
  CHECK_THAT( 0.9999958        / normalisation01, WithinRel( distributions.distributions()[1].cdf().values()[4] ) );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[8].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[8].cdf().energies()[1] ) );
  CHECK_THAT( 1.06e+7   , WithinRel( distributions.distributions()[8].cdf().energies()[53] ) );
  CHECK_THAT( 1.07495e+7, WithinRel( distributions.distributions()[8].cdf().energies()[54] ) );
  CHECK_THAT( 0.               / normalisation08, WithinRel( distributions.distributions()[8].cdf().values()[0] ) );
  CHECK_THAT( 0.005522         / normalisation08, WithinRel( distributions.distributions()[8].cdf().values()[1] ) );
  CHECK_THAT( 0.9999917825     / normalisation08, WithinRel( distributions.distributions()[8].cdf().values()[53] ) );
  CHECK_THAT( 0.99999764476875 / normalisation08, WithinRel( distributions.distributions()[8].cdf().values()[54] ) );
  CHECK_THAT( 0.        , WithinRel( distributions.distributions()[9].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( distributions.distributions()[9].cdf().energies()[1] ) );
  CHECK_THAT( 1.26e+7   , WithinRel( distributions.distributions()[9].cdf().energies()[63] ) );
  CHECK_THAT( 1.27495e+7, WithinRel( distributions.distributions()[9].cdf().energies()[64] ) );
  CHECK_THAT( 0.               / normalisation09, WithinRel( distributions.distributions()[9].cdf().values()[0] ) );
  CHECK_THAT( 0.0041818        / normalisation09, WithinRel( distributions.distributions()[9].cdf().values()[1] ) );
  CHECK_THAT( 0.9999922615     / normalisation09, WithinRel( distributions.distributions()[9].cdf().values()[63] ) );
  CHECK_THAT( 0.99999821122625 / normalisation09, WithinRel( distributions.distributions()[9].cdf().values()[64] ) );
  CHECK( 9 == distributions.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == distributions.interpolants()[0] );
}