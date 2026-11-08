// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "njoy/format/endf/read/createAngularDistributions.hpp"

// other includes
#include "ENDFtk/tree/fromFile.hpp"

// convenience typedefs
using namespace njoy::dryad;
using namespace njoy::format;

using AngularDistributions = std::variant< IsotropicAngularDistributions,
                                           LegendreAngularDistributions,
                                           TabulatedAngularDistributions,
                                           MixedAngularDistributions >;

void verifyNeutronMF4LTT2Chunk( const AngularDistributions&, bool );

SCENARIO( "createTabulatedAngularDistributions" ) {

  GIVEN( "ENDF MF4 LTT = 2" ) {

    using TabulatedDistributions = njoy::ENDFtk::section::Type< 4 >::TabulatedDistributions;

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "n-003_Li_007.endf" );
    auto section = tape.materials().front().section( 4, 16 ).parse< 4 >();

    WHEN( "a single parsed MF4 LTT = 2 is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createAngularDistributions( section, false, true );
        auto chunk2 = endf::read::createAngularDistributions( section, true, true );

        verifyNeutronMF4LTT2Chunk( chunk1, false );
        verifyNeutronMF4LTT2Chunk( chunk2, true );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO

void verifyNeutronMF4LTT2Chunk( const AngularDistributions& chunk, bool normalise ) {

  CHECK( true == std::holds_alternative< TabulatedAngularDistributions >( chunk ) );
  decltype(auto) distributions = std::get< TabulatedAngularDistributions >( chunk );

  CHECK( 10 == distributions.numberPoints() );
  CHECK( 1 == distributions.numberRegions() );
  CHECK( 10 == distributions.grid().size() );
  CHECK( 10 == distributions.distributions().size() );
  CHECK( 1 == distributions.boundaries().size() );
  CHECK( 1 == distributions.interpolants().size() );
  CHECK_THAT( 8.292880e+6, WithinRel( distributions.grid()[0] ) );
  CHECK_THAT( 8.500000e+6, WithinRel( distributions.grid()[1] ) );
  CHECK_THAT( 1.800000e+7, WithinRel( distributions.grid()[8] ) );
  CHECK_THAT( 2.000000e+7, WithinRel( distributions.grid()[9] ) );
  CHECK( 11 == distributions.distributions()[0].pdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[0].pdf().values().size() );
  CHECK( 11 == distributions.distributions()[1].pdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[1].pdf().values().size() );
  CHECK( 11 == distributions.distributions()[8].pdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[8].pdf().values().size() );
  CHECK( 11 == distributions.distributions()[9].pdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[9].pdf().values().size() );

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation00 = 1.;
  double normalisation01 = normalise ? .9999958 : 1.;
  double normalisation08 = normalise ? 1.000002 : 1.;
  double normalisation09 = normalise ? .999998 : 1.;

  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[0].pdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[0].pdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[0].pdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[0].pdf().cosines()[10] ) );
  CHECK_THAT(  0. / normalisation00         , WithinRel( distributions.distributions()[0].pdf().values()[0] ) );
  CHECK_THAT(  0. / normalisation00         , WithinRel( distributions.distributions()[0].pdf().values()[1] ) );
  CHECK_THAT(  0. / normalisation00         , WithinRel( distributions.distributions()[0].pdf().values()[9] ) );
  CHECK_THAT(  10. / normalisation00        , WithinRel( distributions.distributions()[0].pdf().values()[10] ) );
  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[1].pdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[1].pdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[1].pdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[1].pdf().cosines()[10] ) );
  CHECK_THAT(  0. / normalisation01         , WithinRel( distributions.distributions()[1].pdf().values()[0] ) );
  CHECK_THAT(  0. / normalisation01         , WithinRel( distributions.distributions()[1].pdf().values()[1] ) );
  CHECK_THAT(  2.16660 / normalisation01    , WithinRel( distributions.distributions()[1].pdf().values()[9] ) );
  CHECK_THAT(  4.19050 / normalisation01    , WithinRel( distributions.distributions()[1].pdf().values()[10] ) );
  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[8].pdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[8].pdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[8].pdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[8].pdf().cosines()[10] ) );
  CHECK_THAT(  2.452200e-1 / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[0] ) );
  CHECK_THAT(  2.707000e-1 / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[1] ) );
  CHECK_THAT(  7.996600e-1 / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[9] ) );
  CHECK_THAT(  8.857000e-1 / normalisation08, WithinRel( distributions.distributions()[8].pdf().values()[10] ) );
  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[9].pdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[9].pdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[9].pdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[9].pdf().cosines()[10] ) );
  CHECK_THAT(  2.533600e-1 / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[0] ) );
  CHECK_THAT(  2.785700e-1 / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[1] ) );
  CHECK_THAT(  7.863000e-1 / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[9] ) );
  CHECK_THAT(  8.672000e-1 / normalisation09, WithinRel( distributions.distributions()[9].pdf().values()[10] ) );

  CHECK( 11 == distributions.distributions()[0].cdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[0].cdf().values().size() );
  CHECK( 11 == distributions.distributions()[1].cdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[1].cdf().values().size() );
  CHECK( 11 == distributions.distributions()[8].cdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[8].cdf().values().size() );
  CHECK( 11 == distributions.distributions()[9].cdf().cosines().size() );
  CHECK( 11 == distributions.distributions()[9].cdf().values().size() );

  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[0].cdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[0].cdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[0].cdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[0].cdf().cosines()[10] ) );
  CHECK_THAT(  0. / normalisation00         , WithinRel( distributions.distributions()[0].cdf().values()[0] ) );
  CHECK_THAT(  0. / normalisation00         , WithinRel( distributions.distributions()[0].cdf().values()[1] ) );
  CHECK_THAT(  0. / normalisation00         , WithinRel( distributions.distributions()[0].cdf().values()[9] ) );
  CHECK_THAT(  1. / normalisation00         , WithinRel( distributions.distributions()[0].cdf().values()[10] ) );
  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[1].cdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[1].cdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[1].cdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[1].cdf().cosines()[10] ) );
  CHECK_THAT(  0. / normalisation01         , WithinRel( distributions.distributions()[1].cdf().values()[0] ) );
  CHECK_THAT(  0. / normalisation01         , WithinRel( distributions.distributions()[1].cdf().values()[1] ) );
  CHECK_THAT(  0.3642858 / normalisation01  , WithinRel( distributions.distributions()[1].cdf().values()[9] ) );
  CHECK_THAT(  0.9999958 / normalisation01  , WithinRel( distributions.distributions()[1].cdf().values()[10] ) );
  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[8].cdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[8].cdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[8].cdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[8].cdf().cosines()[10] ) );
  CHECK_THAT(  0.       / normalisation08   , WithinRel( distributions.distributions()[8].cdf().values()[0] ) );
  CHECK_THAT(  0.051592 / normalisation08   , WithinRel( distributions.distributions()[8].cdf().values()[1] ) );
  CHECK_THAT(  0.831466 / normalisation08   , WithinRel( distributions.distributions()[8].cdf().values()[9] ) );
  CHECK_THAT(  1.000002 / normalisation08   , WithinRel( distributions.distributions()[8].cdf().values()[10] ) );
  CHECK_THAT( -1.                           , WithinRel( distributions.distributions()[9].cdf().cosines()[0] ) );
  CHECK_THAT( -0.8                          , WithinRel( distributions.distributions()[9].cdf().cosines()[1] ) );
  CHECK_THAT(  0.8                          , WithinRel( distributions.distributions()[9].cdf().cosines()[9] ) );
  CHECK_THAT(  1.                           , WithinRel( distributions.distributions()[9].cdf().cosines()[10] ) );
  CHECK_THAT(  0.       / normalisation09   , WithinRel( distributions.distributions()[9].cdf().values()[0] ) );
  CHECK_THAT(  0.053193 / normalisation09   , WithinRel( distributions.distributions()[9].cdf().values()[1] ) );
  CHECK_THAT(  0.834648 / normalisation09   , WithinRel( distributions.distributions()[9].cdf().values()[9] ) );
  CHECK_THAT(  0.999998 / normalisation09   , WithinRel( distributions.distributions()[9].cdf().values()[10] ) );

  CHECK( 9 == distributions.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == distributions.interpolants()[0] );
}
