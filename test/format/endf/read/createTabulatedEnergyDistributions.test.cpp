// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "njoy/format/endf/read/createTabulatedEnergyDistributions.hpp"

// other includes
#include "ENDFtk/tree/fromFile.hpp"

// convenience typedefs
using namespace njoy::dryad;
using namespace njoy::format;

void verifyTabulatedNeutronChunk( const TabulatedEnergyDistributions&, bool );
void verifyElectronChunk( const TabulatedEnergyDistributions&, bool );

SCENARIO( "createTabulatedEnergyDistribution" ) {

  GIVEN( "ENDF MF5 LF = 1 TabulatedSpectrum" ) {

    using TabulatedSpectrum = njoy::ENDFtk::section::Type< 5 >::TabulatedSpectrum;

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "n-003_Li_007.endf" );
    auto section = tape.materials().front().section( 5, 16 ).parse< 5 >();
    auto distribution = std::get< TabulatedSpectrum >( section.partialDistributions()[0].distribution() );

    WHEN( "a single parsed MF5 TabulatedSpectrum is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createTabulatedEnergyDistributions( distribution, false, true );
        auto chunk2 = endf::read::createTabulatedEnergyDistributions( distribution, true, true );

        verifyTabulatedNeutronChunk( chunk1, false );
        verifyTabulatedNeutronChunk( chunk2, true );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "ENDF MF26 LAW = 1 LegendreCoefficients with NA = 0" ) {

    using ContinuumEnergyAngle = njoy::ENDFtk::section::Type< 26 >::ContinuumEnergyAngle;

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "e-001_H_000.endf" );
    auto section = tape.materials().front().section( 26, 527 ).parse< 26 >();
    auto distribution = std::get< ContinuumEnergyAngle >( section.reactionProducts()[0].distribution() );

    WHEN( "a single parsed MF26 multiplicity is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createTabulatedEnergyDistributions( distribution, false, true );
        auto chunk2 = endf::read::createTabulatedEnergyDistributions( distribution, true, true );

        verifyElectronChunk( chunk1, false );
        verifyElectronChunk( chunk2, true );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO

void verifyTabulatedNeutronChunk( const TabulatedEnergyDistributions& chunk, bool normalise ) {

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation00 = normalise ? 1.               : 1.;
  double normalisation01 = normalise ? 0.9999958        : 1.;
  double normalisation08 = normalise ? 0.99999764476875 : 1.;
  double normalisation09 = normalise ? 0.99999821122625 : 1.;

  CHECK( 10 == chunk.numberPoints() );
  CHECK( 1 == chunk.numberRegions() );
  CHECK( 10 == chunk.grid().size() );
  CHECK( 10 == chunk.distributions().size() );
  CHECK( 1 == chunk.boundaries().size() );
  CHECK( 1 == chunk.interpolants().size() );
  CHECK_THAT( 8.29288e+6, WithinRel( chunk.grid()[0] ) );
  CHECK_THAT( 8.5e+6    , WithinRel( chunk.grid()[1] ) );
  CHECK_THAT( 1.8e+7    , WithinRel( chunk.grid()[8] ) );
  CHECK_THAT( 2e+7      , WithinRel( chunk.grid()[9] ) );
  CHECK(  3 == chunk.distributions()[0].pdf().energies().size() );
  CHECK(  3 == chunk.distributions()[0].pdf().values().size() );
  CHECK(  5 == chunk.distributions()[1].pdf().energies().size() );
  CHECK(  5 == chunk.distributions()[1].pdf().values().size() );
  CHECK( 55 == chunk.distributions()[8].pdf().energies().size() );
  CHECK( 55 == chunk.distributions()[8].pdf().values().size() );
  CHECK( 65 == chunk.distributions()[9].pdf().energies().size() );
  CHECK( 65 == chunk.distributions()[9].pdf().values().size() );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[0].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[0].pdf().energies()[1] ) );
  CHECK_THAT( 4e+5      , WithinRel( chunk.distributions()[0].pdf().energies()[2] ) );
  CHECK_THAT( 0.         / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[0] ) );
  CHECK_THAT( 5e-6       / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[1] ) );
  CHECK_THAT( 0.         / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[2] ) );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[1].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[1].pdf().energies()[1] ) );
  CHECK_THAT( 6e+5      , WithinRel( chunk.distributions()[1].pdf().energies()[3] ) );
  CHECK_THAT( 8e+5      , WithinRel( chunk.distributions()[1].pdf().energies()[4] ) );
  CHECK_THAT( 0.         / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[0] ) );
  CHECK_THAT( 3.3698e-6  / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[1] ) );
  CHECK_THAT( 8.8179e-8  / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[3] ) );
  CHECK_THAT( 0.         / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[4] ) );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[8].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[8].pdf().energies()[1] ) );
  CHECK_THAT( 1.06e+7   , WithinRel( chunk.distributions()[8].pdf().energies()[53] ) );
  CHECK_THAT( 1.07495e+7, WithinRel( chunk.distributions()[8].pdf().energies()[54] ) );
  CHECK_THAT( 0.         / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[0] ) );
  CHECK_THAT( 5.522e-8   / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[1] ) );
  CHECK_THAT( 7.8425e-11 / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[53] ) );
  CHECK_THAT( 0.         / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[54] ) );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[9].pdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[9].pdf().energies()[1] ) );
  CHECK_THAT( 1.26e+7   , WithinRel( chunk.distributions()[9].pdf().energies()[63] ) );
  CHECK_THAT( 1.27495e+7, WithinRel( chunk.distributions()[9].pdf().energies()[64] ) );
  CHECK_THAT( 0.         / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[0] ) );
  CHECK_THAT( 4.1818e-8  / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[1] ) );
  CHECK_THAT( 7.9595e-11 / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[63] ) );
  CHECK_THAT( 0.         / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[64] ) );
  CHECK(  3 == chunk.distributions()[0].cdf().energies().size() );
  CHECK(  3 == chunk.distributions()[0].cdf().values().size() );
  CHECK(  5 == chunk.distributions()[1].cdf().energies().size() );
  CHECK(  5 == chunk.distributions()[1].cdf().values().size() );
  CHECK( 55 == chunk.distributions()[8].cdf().energies().size() );
  CHECK( 55 == chunk.distributions()[8].cdf().values().size() );
  CHECK( 65 == chunk.distributions()[9].cdf().energies().size() );
  CHECK( 65 == chunk.distributions()[9].cdf().values().size() );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[0].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[0].cdf().energies()[1] ) );
  CHECK_THAT( 4e+5      , WithinRel( chunk.distributions()[0].cdf().energies()[2] ) );
  CHECK_THAT( 0.               / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[0] ) );
  CHECK_THAT( 0.5              / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[1] ) );
  CHECK_THAT( 1.               / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[2] ) );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[1].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[1].cdf().energies()[1] ) );
  CHECK_THAT( 6e+5      , WithinRel( chunk.distributions()[1].cdf().energies()[3] ) );
  CHECK_THAT( 8e+5      , WithinRel( chunk.distributions()[1].cdf().energies()[4] ) );
  CHECK_THAT( 0.               / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[0] ) );
  CHECK_THAT( 0.33698          / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[1] ) );
  CHECK_THAT( 0.9911779        / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[3] ) );
  CHECK_THAT( 0.9999958        / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[4] ) );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[8].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[8].cdf().energies()[1] ) );
  CHECK_THAT( 1.06e+7   , WithinRel( chunk.distributions()[8].cdf().energies()[53] ) );
  CHECK_THAT( 1.07495e+7, WithinRel( chunk.distributions()[8].cdf().energies()[54] ) );
  CHECK_THAT( 0.               / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[0] ) );
  CHECK_THAT( 0.005522         / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[1] ) );
  CHECK_THAT( 0.9999917825     / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[53] ) );
  CHECK_THAT( 0.99999764476875 / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[54] ) );
  CHECK_THAT( 0.        , WithinRel( chunk.distributions()[9].cdf().energies()[0] ) );
  CHECK_THAT( 2e+5      , WithinRel( chunk.distributions()[9].cdf().energies()[1] ) );
  CHECK_THAT( 1.26e+7   , WithinRel( chunk.distributions()[9].cdf().energies()[63] ) );
  CHECK_THAT( 1.27495e+7, WithinRel( chunk.distributions()[9].cdf().energies()[64] ) );
  CHECK_THAT( 0.               / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[0] ) );
  CHECK_THAT( 0.0041818        / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[1] ) );
  CHECK_THAT( 0.9999922615     / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[63] ) );
  CHECK_THAT( 0.99999821122625 / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[64] ) );
  CHECK( 9 == chunk.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == chunk.interpolants()[0] );
}

void verifyElectronChunk( const TabulatedEnergyDistributions& chunk, bool normalise ) {

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation00 = normalise ? 0.99999998809250 : 1.;
  double normalisation01 = normalise ? 0.99999998353900 : 1.;
  double normalisation08 = normalise ? 0.99999973884057 : 1.;
  double normalisation09 = normalise ? 0.99999993564706 : 1.;

  CHECK( 10 == chunk.numberPoints() );
  CHECK( 1 == chunk.numberRegions() );
  CHECK( 10 == chunk.grid().size() );
  CHECK( 10 == chunk.distributions().size() );
  CHECK( 1 == chunk.boundaries().size() );
  CHECK( 1 == chunk.interpolants().size() );
  CHECK_THAT(   10.   , WithinRel( chunk.grid()[0] ) );
  CHECK_THAT(   20.736, WithinRel( chunk.grid()[1] ) );
  CHECK_THAT(   1e+7  , WithinRel( chunk.grid()[8] ) );
  CHECK_THAT(   1e+11 , WithinRel( chunk.grid()[9] ) );
  CHECK(  17 == chunk.distributions()[0].pdf().energies().size() );
  CHECK(  17 == chunk.distributions()[0].pdf().values().size() );
  CHECK(  19 == chunk.distributions()[1].pdf().energies().size() );
  CHECK(  19 == chunk.distributions()[1].pdf().values().size() );
  CHECK(  85 == chunk.distributions()[8].pdf().energies().size() );
  CHECK(  85 == chunk.distributions()[8].pdf().values().size() );
  CHECK( 111 == chunk.distributions()[9].pdf().energies().size() );
  CHECK( 111 == chunk.distributions()[9].pdf().values().size() );
  CHECK_THAT(        0.1        , WithinRel( chunk.distributions()[0].pdf().energies()[0] ) );
  CHECK_THAT(        0.133352   , WithinRel( chunk.distributions()[0].pdf().energies()[1] ) );
  CHECK_THAT(        9.9        , WithinRel( chunk.distributions()[0].pdf().energies()[15] ) );
  CHECK_THAT(       10.         , WithinRel( chunk.distributions()[0].pdf().energies()[16] ) );
  CHECK_THAT(        2.1394     / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[0] ) );
  CHECK_THAT(        1.60421    / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[1] ) );
  CHECK_THAT(         .0214392  / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[15] ) );
  CHECK_THAT(         .0212245  / normalisation00, WithinRel( chunk.distributions()[0].pdf().values()[16] ) );
  CHECK_THAT(       0.1         , WithinRel( chunk.distributions()[1].pdf().energies()[0] ) );
  CHECK_THAT(       0.14608     , WithinRel( chunk.distributions()[1].pdf().energies()[1] ) );
  CHECK_THAT(      20.5286      , WithinRel( chunk.distributions()[1].pdf().energies()[17] ) );
  CHECK_THAT(      20.736       , WithinRel( chunk.distributions()[1].pdf().energies()[18] ) );
  CHECK_THAT(       1.84823     / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[0] ) );
  CHECK_THAT(       1.26507     / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[1] ) );
  CHECK_THAT(        .00885527  / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[17] ) );
  CHECK_THAT(        .00876641  / normalisation01, WithinRel( chunk.distributions()[1].pdf().values()[18] ) );
  CHECK_THAT(        .100000000 , WithinRel( chunk.distributions()[8].pdf().energies()[0] ) );
  CHECK_THAT(        .128640000 , WithinRel( chunk.distributions()[8].pdf().energies()[1] ) );
  CHECK_THAT( 9981470.          , WithinRel( chunk.distributions()[8].pdf().energies()[83] ) );
  CHECK_THAT(    1e+7           , WithinRel( chunk.distributions()[8].pdf().energies()[84] ) );
  CHECK_THAT(        .608334000 / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[0] ) );
  CHECK_THAT(        .472898000 / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[1] ) );
  CHECK_THAT(       9.28343e-12 / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[83] ) );
  CHECK_THAT(       5.8374e-12  / normalisation08, WithinRel( chunk.distributions()[8].pdf().values()[84] ) );
  CHECK_THAT(        .100000000 , WithinRel( chunk.distributions()[9].pdf().energies()[0] ) );
  CHECK_THAT(        .148551000 , WithinRel( chunk.distributions()[9].pdf().energies()[1] ) );
  CHECK_THAT(       9.99082E+10 , WithinRel( chunk.distributions()[9].pdf().energies()[109] ) );
  CHECK_THAT(   1e+11           , WithinRel( chunk.distributions()[9].pdf().energies()[110] ) );
  CHECK_THAT(       .365591000  / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[0] ) );
  CHECK_THAT(       .246105000  / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[1] ) );
  CHECK_THAT(      9.06486E-16  / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[109] ) );
  CHECK_THAT(      5.16344E-16  / normalisation09, WithinRel( chunk.distributions()[9].pdf().values()[110] ) );
  CHECK(  17 == chunk.distributions()[0].cdf().energies().size() );
  CHECK(  17 == chunk.distributions()[0].cdf().values().size() );
  CHECK(  19 == chunk.distributions()[1].cdf().energies().size() );
  CHECK(  19 == chunk.distributions()[1].cdf().values().size() );
  CHECK(  85 == chunk.distributions()[8].cdf().energies().size() );
  CHECK(  85 == chunk.distributions()[8].cdf().values().size() );
  CHECK( 111 == chunk.distributions()[9].cdf().energies().size() );
  CHECK( 111 == chunk.distributions()[9].cdf().values().size() );
  CHECK_THAT(        0.1        , WithinRel( chunk.distributions()[0].cdf().energies()[0] ) );
  CHECK_THAT(        0.133352   , WithinRel( chunk.distributions()[0].cdf().energies()[1] ) );
  CHECK_THAT(        9.9        , WithinRel( chunk.distributions()[0].cdf().energies()[15] ) );
  CHECK_THAT(       10.         , WithinRel( chunk.distributions()[0].cdf().energies()[16] ) );
  CHECK_THAT(   0.              / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[0] ) );
  CHECK_THAT(   0.06242844036   / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[1] ) );
  CHECK_THAT(   0.9978668030925 / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[15] ) );
  CHECK_THAT(   0.9999999880925 / normalisation00, WithinRel( chunk.distributions()[0].cdf().values()[16] ) );
  CHECK_THAT(       0.1         , WithinRel( chunk.distributions()[1].cdf().energies()[0] ) );
  CHECK_THAT(       0.14608     , WithinRel( chunk.distributions()[1].cdf().energies()[1] ) );
  CHECK_THAT(      20.5286      , WithinRel( chunk.distributions()[1].cdf().energies()[17] ) );
  CHECK_THAT(      20.736       , WithinRel( chunk.distributions()[1].cdf().energies()[18] ) );
  CHECK_THAT(   0.              / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[0] ) );
  CHECK_THAT(   0.071730432     / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[1] ) );
  CHECK_THAT(   0.998172615323  / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[17] ) );
  CHECK_THAT(   0.9999999835390 / normalisation01, WithinRel( chunk.distributions()[1].cdf().values()[18] ) );
  CHECK_THAT(        .100000000 , WithinRel( chunk.distributions()[8].cdf().energies()[0] ) );
  CHECK_THAT(        .128640000 , WithinRel( chunk.distributions()[8].cdf().energies()[1] ) );
  CHECK_THAT( 9981470.          , WithinRel( chunk.distributions()[8].cdf().energies()[83] ) );
  CHECK_THAT(    1e+7           , WithinRel( chunk.distributions()[8].cdf().energies()[84] ) );
  CHECK_THAT(   0.              / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[0] ) );
  CHECK_THAT(   0.01548324224   / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[1] ) );
  CHECK_THAT(   0.99999959874608 / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[83] ) );
  CHECK_THAT(   0.99999973884057 / normalisation08, WithinRel( chunk.distributions()[8].cdf().values()[84] ) );
  CHECK_THAT(        .100000000 , WithinRel( chunk.distributions()[9].cdf().energies()[0] ) );
  CHECK_THAT(        .148551000 , WithinRel( chunk.distributions()[9].cdf().energies()[1] ) );
  CHECK_THAT(       9.99082E+10 , WithinRel( chunk.distributions()[9].cdf().energies()[109] ) );
  CHECK_THAT(   1e+11           , WithinRel( chunk.distributions()[9].cdf().energies()[110] ) );
  CHECK_THAT(   0.              / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[0] ) );
  CHECK_THAT(   0.014849226248  / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[1] ) );
  CHECK_THAT(   0.99999987033916 / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[109] ) );
  CHECK_THAT(   0.99999993564706 / normalisation09, WithinRel( chunk.distributions()[9].cdf().values()[110] ) );
  CHECK( 9 == chunk.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == chunk.interpolants()[0] );
}
