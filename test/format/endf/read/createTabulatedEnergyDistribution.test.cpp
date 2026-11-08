// include Catch2
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
using Catch::Matchers::WithinRel;

// what we are testing
#include "njoy/format/endf/read/createTabulatedEnergyDistribution.hpp"

// other includes
#include "ENDFtk/tree/fromFile.hpp"

// convenience typedefs
using namespace njoy::dryad;
using namespace njoy::format;

void verifyTabulatedNeutronChunk( const TabulatedEnergyDistribution&, bool );
void verifyElectronChunk( const TabulatedEnergyDistribution&, bool );

SCENARIO( "createTabulatedEnergyDistribution" ) {

  GIVEN( "ENDF MF5 LF = 1 TabulatedSpectrum" ) {

    using TabulatedSpectrum = njoy::ENDFtk::section::Type< 5 >::TabulatedSpectrum;

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "n-003_Li_007.endf" );
    auto section = tape.materials().front().section( 5, 16 ).parse< 5 >();
    auto distribution = std::get< TabulatedSpectrum >( section.partialDistributions()[0].distribution() );

    WHEN( "a single parsed MF5 OutgoingEnergyDistribution entry is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createTabulatedEnergyDistribution( distribution.outgoingDistributions()[2], false );
        auto chunk2 = endf::read::createTabulatedEnergyDistribution( distribution.outgoingDistributions()[2], true );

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

        auto chunk1 = endf::read::createTabulatedEnergyDistribution( distribution.distributions()[0],
                                                                     InterpolationType::LinearLinear, false );
        auto chunk2 = endf::read::createTabulatedEnergyDistribution( distribution.distributions()[0],
                                                                     InterpolationType::LinearLinear, true );

        verifyElectronChunk( chunk1, false );
        verifyElectronChunk( chunk2, true );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO

void verifyTabulatedNeutronChunk( const TabulatedEnergyDistribution& chunk, bool normalise ) {

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation = normalise ? 1.000003400 : 1.;

  decltype(auto) pdf = chunk.pdf();
  CHECK( true == pdf.isLinearised() );
  CHECK( 8 == pdf.numberPoints() );
  CHECK( 1 == pdf.numberRegions() );
  CHECK( 8 == pdf.energies().size() );
  CHECK( 8 == pdf.values().size() );
  CHECK( 1 == pdf.boundaries().size() );
  CHECK( 1 == pdf.interpolants().size() );
  CHECK_THAT(  0.    , WithinRel( pdf.energies()[0] ) );
  CHECK_THAT(  2e+5  , WithinRel( pdf.energies()[1] ) );
  CHECK_THAT(  1.2e+6, WithinRel( pdf.energies()[6] ) );
  CHECK_THAT(  1.4e+6, WithinRel( pdf.energies()[7] ) );
  CHECK_THAT(  0.          / normalisation, WithinRel( pdf.values()[0] ) );
  CHECK_THAT(  1.670800e-6 / normalisation, WithinRel( pdf.values()[1] ) );
  CHECK_THAT(  3.143700e-8 / normalisation, WithinRel( pdf.values()[6] ) );
  CHECK_THAT(  0.          / normalisation, WithinRel( pdf.values()[7] ) );
  CHECK( 7 == pdf.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == pdf.interpolants()[0] );

  decltype(auto) cdf = chunk.cdf();
  CHECK( true == cdf.isLinearised() );
  CHECK( 8 == cdf.numberPoints() );
  CHECK( 1 == cdf.numberRegions() );
  CHECK( 8 == cdf.energies().size() );
  CHECK( 8 == cdf.values().size() );
  CHECK( 1 == cdf.boundaries().size() );
  CHECK( 1 == cdf.interpolants().size() );
  CHECK_THAT(  0.    , WithinRel( cdf.energies()[0] ) );
  CHECK_THAT(  2e+5  , WithinRel( cdf.energies()[1] ) );
  CHECK_THAT(  1.2e+6, WithinRel( cdf.energies()[6] ) );
  CHECK_THAT(  1.4e+6, WithinRel( cdf.energies()[7] ) );
  CHECK_THAT(  0.        / normalisation, WithinRel( cdf.values()[0] ) );
  CHECK_THAT(  0.16708   / normalisation, WithinRel( cdf.values()[1] ) );
  CHECK_THAT(  0.9968597 / normalisation, WithinRel( cdf.values()[6] ) );
  CHECK_THAT(  1.0000034 / normalisation, WithinRel( cdf.values()[7] ) );
  CHECK( 7 == cdf.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == cdf.interpolants()[0] );
}

void verifyElectronChunk( const TabulatedEnergyDistribution& chunk, bool normalise ) {

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation = normalise ? 0.99999998809250 : 1.;

  decltype(auto) pdf = chunk.pdf();
  CHECK( true == pdf.isLinearised() );
  CHECK( 17 == pdf.numberPoints() );
  CHECK( 1 == pdf.numberRegions() );
  CHECK( 17 == pdf.energies().size() );
  CHECK( 17 == pdf.values().size() );
  CHECK( 1 == pdf.boundaries().size() );
  CHECK( 1 == pdf.interpolants().size() );
  CHECK_THAT(  0.1     , WithinRel( pdf.energies()[0] ) );
  CHECK_THAT(  0.133352, WithinRel( pdf.energies()[1] ) );
  CHECK_THAT(  9.9     , WithinRel( pdf.energies()[15] ) );
  CHECK_THAT( 10.      , WithinRel( pdf.energies()[16] ) );
  CHECK_THAT(  2.1394    / normalisation, WithinRel( pdf.values()[0] ) );
  CHECK_THAT(  1.60421   / normalisation, WithinRel( pdf.values()[1] ) );
  CHECK_THAT(   .0214392 / normalisation, WithinRel( pdf.values()[15] ) );
  CHECK_THAT(   .0212245 / normalisation, WithinRel( pdf.values()[16] ) );
  CHECK( 16 == pdf.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == pdf.interpolants()[0] );

  decltype(auto) cdf = chunk.cdf();
  CHECK( true == cdf.isLinearised() );
  CHECK( 17 == cdf.numberPoints() );
  CHECK( 1 == cdf.numberRegions() );
  CHECK( 17 == cdf.energies().size() );
  CHECK( 17 == cdf.values().size() );
  CHECK( 1 == cdf.boundaries().size() );
  CHECK( 1 == cdf.interpolants().size() );
  CHECK_THAT(  0.1     , WithinRel( cdf.energies()[0] ) );
  CHECK_THAT(  0.133352, WithinRel( cdf.energies()[1] ) );
  CHECK_THAT(  9.9     , WithinRel( cdf.energies()[15] ) );
  CHECK_THAT( 10.      , WithinRel( cdf.energies()[16] ) );
  CHECK_THAT(  0.              / normalisation, WithinRel( cdf.values()[0] ) );
  CHECK_THAT(  0.06242844036   / normalisation, WithinRel( cdf.values()[1] ) );
  CHECK_THAT(  0.9978668030925 / normalisation, WithinRel( cdf.values()[15] ) );
  CHECK_THAT(  0.9999999880925 / normalisation, WithinRel( cdf.values()[16] ) );
  CHECK( 16 == cdf.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == cdf.interpolants()[0] );
}
