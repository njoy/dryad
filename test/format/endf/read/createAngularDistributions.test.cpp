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

void verifyNeutronMF4LTT1Chunk( const AngularDistributions& );
void verifyNeutronMF4LTT2Chunk( const AngularDistributions&, bool );
void verifyNeutronMF4LTT3Chunk( const AngularDistributions&, bool );

SCENARIO( "createAngularDistributions" ) {

  GIVEN( "ENDF MF4 Legendre angular distributions" ) {

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "n-001_H_001.endf" );
    auto section = tape.materials().front().section( 4, 2 ).parse< 4 >();

    WHEN( "a single parsed MF4 LTT = 1 is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createAngularDistributions( section, false, true );
        auto chunk2 = endf::read::createAngularDistributions( section, true, true );

        verifyNeutronMF4LTT1Chunk( chunk1 );
        verifyNeutronMF4LTT1Chunk( chunk2 );
      } // THEN
    } // WHEN
  } // GIVEN

  GIVEN( "ENDF MF4 tabulated angular distributions" ) {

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

  GIVEN( "ENDF MF4 mixed angular distributions" ) {

    using Tape = njoy::ENDFtk::tree::Tape;
    auto tape = njoy::ENDFtk::tree::fromFile< Tape >( "n-010_Ne_022.endf" );
    auto section = tape.materials().front().section( 4, 2 ).parse< 4 >();

    WHEN( "a single parsed MF4 MixedDistributions is given" ) {

      THEN( "it can be converted" ) {

        auto chunk1 = endf::read::createAngularDistributions( section, false, true );
        auto chunk2 = endf::read::createAngularDistributions( section, true, true );

        verifyNeutronMF4LTT3Chunk( chunk1, false );
        verifyNeutronMF4LTT3Chunk( chunk2, true );
      } // THEN
    } // WHEN
  } // GIVEN
} // SCENARIO

void verifyNeutronMF4LTT1Chunk( const AngularDistributions& chunk ) {

  CHECK( true == std::holds_alternative< LegendreAngularDistributions >( chunk ) );
  decltype(auto) distributions = std::get< LegendreAngularDistributions >( chunk );

  // MF4 sections assume that the first coefficient is 0.5 so it is always normalised

  CHECK( 153 == distributions.numberPoints() );
  CHECK( 1 == distributions.numberRegions() );
  CHECK( 153 == distributions.grid().size() );
  CHECK( 153 == distributions.distributions().size() );
  CHECK( 1 == distributions.boundaries().size() );
  CHECK( 1 == distributions.interpolants().size() );
  CHECK_THAT( 1e-5   , WithinRel( distributions.grid()[0] ) );
  CHECK_THAT( 2e-5   , WithinRel( distributions.grid()[1] ) );
  CHECK_THAT( 1.95e+7, WithinRel( distributions.grid()[151] ) );
  CHECK_THAT( 2e+7   , WithinRel( distributions.grid()[152] ) );
  CHECK( 7 == distributions.distributions()[0].pdf().coefficients().size() );
  CHECK( 7 == distributions.distributions()[1].pdf().coefficients().size() );
  CHECK( 7 == distributions.distributions()[151].pdf().coefficients().size() );
  CHECK( 7 == distributions.distributions()[152].pdf().coefficients().size() );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[0].pdf().coefficients()[0] ) );
  CHECK_THAT( -1.7511000E-14  , WithinRel( distributions.distributions()[0].pdf().coefficients()[1] ) );
  CHECK_THAT( -2.5280750E-16  , WithinRel( distributions.distributions()[0].pdf().coefficients()[2] ) );
  CHECK_THAT( -6.4002050E-17  , WithinRel( distributions.distributions()[0].pdf().coefficients()[3] ) );
  CHECK_THAT(  1.3653765E-16  , WithinRel( distributions.distributions()[0].pdf().coefficients()[4] ) );
  CHECK_THAT( -1.7067215E-17  , WithinRel( distributions.distributions()[0].pdf().coefficients()[5] ) );
  CHECK_THAT(  2.5600835E-17  , WithinRel( distributions.distributions()[0].pdf().coefficients()[6] ) );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[1].pdf().coefficients()[0] ) );
  CHECK_THAT( -3.4846950E-14  , WithinRel( distributions.distributions()[1].pdf().coefficients()[1] ) );
  CHECK_THAT( -1.7387225E-16  , WithinRel( distributions.distributions()[1].pdf().coefficients()[2] ) );
  CHECK_THAT( -9.1736400E-17  , WithinRel( distributions.distributions()[1].pdf().coefficients()[3] ) );
  CHECK_THAT( -2.9867625E-17  , WithinRel( distributions.distributions()[1].pdf().coefficients()[4] ) );
  CHECK_THAT( -3.4134430E-17  , WithinRel( distributions.distributions()[1].pdf().coefficients()[5] ) );
  CHECK_THAT(  1.8773950E-16  , WithinRel( distributions.distributions()[1].pdf().coefficients()[6] ) );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[151].pdf().coefficients()[0] ) );
  CHECK_THAT( -2.4240045E-02  , WithinRel( distributions.distributions()[151].pdf().coefficients()[1] ) );
  CHECK_THAT(  1.7942750E-02  , WithinRel( distributions.distributions()[151].pdf().coefficients()[2] ) );
  CHECK_THAT( -2.54685165E-03 , WithinRel( distributions.distributions()[151].pdf().coefficients()[3] ) );
  CHECK_THAT(  1.54781595E-03 , WithinRel( distributions.distributions()[151].pdf().coefficients()[4] ) );
  CHECK_THAT(  4.91773975E-05 , WithinRel( distributions.distributions()[151].pdf().coefficients()[5] ) );
  CHECK_THAT(  3.82748535E-05 , WithinRel( distributions.distributions()[151].pdf().coefficients()[6] ) );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[152].pdf().coefficients()[0] ) );
  CHECK_THAT( -2.41945200E-02 , WithinRel( distributions.distributions()[152].pdf().coefficients()[1] ) );
  CHECK_THAT(  1.95173075E-02 , WithinRel( distributions.distributions()[152].pdf().coefficients()[2] ) );
  CHECK_THAT( -2.71943700E-03 , WithinRel( distributions.distributions()[152].pdf().coefficients()[3] ) );
  CHECK_THAT(  1.69449750E-03 , WithinRel( distributions.distributions()[152].pdf().coefficients()[4] ) );
  CHECK_THAT(  5.25219970E-05 , WithinRel( distributions.distributions()[152].pdf().coefficients()[5] ) );
  CHECK_THAT(  4.48370065E-05 , WithinRel( distributions.distributions()[152].pdf().coefficients()[6] ) );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[0].cdf().coefficients()[0] ) );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[0].cdf().coefficients()[1] ) );
  CHECK_THAT( -5.82785685e-15 , WithinRel( distributions.distributions()[0].cdf().coefficients()[2] ) );
  CHECK_THAT( -6.57323500e-17 , WithinRel( distributions.distributions()[0].cdf().coefficients()[3] ) );
  CHECK_THAT( -7.59158500e-18 , WithinRel( distributions.distributions()[0].cdf().coefficients()[4] ) );
  CHECK_THAT(  1.32015550e-17 , WithinRel( distributions.distributions()[0].cdf().coefficients()[5] ) );
  CHECK_THAT( -1.55156500e-18 , WithinRel( distributions.distributions()[0].cdf().coefficients()[6] ) );
  CHECK_THAT(  1.96929500e-18 , WithinRel( distributions.distributions()[0].cdf().coefficients()[7] ) );
  CHECK_THAT( 0.50000000000001, WithinRel( distributions.distributions()[1].cdf().coefficients()[0] ) );
  CHECK_THAT( 0.5             , WithinRel( distributions.distributions()[1].cdf().coefficients()[1] ) );
  CHECK_THAT( -1.16025448e-14 , WithinRel( distributions.distributions()[1].cdf().coefficients()[2] ) );
  CHECK_THAT( -3.14558250e-17 , WithinRel( distributions.distributions()[1].cdf().coefficients()[3] ) );
  CHECK_THAT( -1.00020700e-17 , WithinRel( distributions.distributions()[1].cdf().coefficients()[4] ) );
  CHECK_THAT( -1.77601250e-17 , WithinRel( distributions.distributions()[1].cdf().coefficients()[5] ) );
  CHECK_THAT( -3.10313000e-18 , WithinRel( distributions.distributions()[1].cdf().coefficients()[6] ) );
  CHECK_THAT(  1.44415000e-17 , WithinRel( distributions.distributions()[1].cdf().coefficients()[7] ) );
  CHECK_THAT(  5.08080015e-01 , WithinRel( distributions.distributions()[151].cdf().coefficients()[0] ) );
  CHECK_THAT(  4.96411450e-01 , WithinRel( distributions.distributions()[151].cdf().coefficients()[1] ) );
  CHECK_THAT( -7.71617905e-03 , WithinRel( distributions.distributions()[151].cdf().coefficients()[2] ) );
  CHECK_THAT(  3.41657045e-03 , WithinRel( distributions.distributions()[151].cdf().coefficients()[3] ) );
  CHECK_THAT( -3.683066225e-04, WithinRel( distributions.distributions()[151].cdf().coefficients()[4] ) );
  CHECK_THAT(  1.690353305e-04, WithinRel( distributions.distributions()[151].cdf().coefficients()[5] ) );
  CHECK_THAT(  4.47067250e-06 , WithinRel( distributions.distributions()[151].cdf().coefficients()[6] ) );
  CHECK_THAT(  2.94421950e-06 , WithinRel( distributions.distributions()[151].cdf().coefficients()[7] ) );
  CHECK_THAT(  5.08064840e-01 , WithinRel( distributions.distributions()[152].cdf().coefficients()[0] ) );
  CHECK_THAT(  4.960965385e-01, WithinRel( distributions.distributions()[152].cdf().coefficients()[1] ) );
  CHECK_THAT( -7.67634900e-03 , WithinRel( distributions.distributions()[152].cdf().coefficients()[2] ) );
  CHECK_THAT(  3.71518400e-03 , WithinRel( distributions.distributions()[152].cdf().coefficients()[3] ) );
  CHECK_THAT( -3.93265727e-04 , WithinRel( distributions.distributions()[152].cdf().coefficients()[4] ) );
  CHECK_THAT(  1.848284995e-04, WithinRel( distributions.distributions()[152].cdf().coefficients()[5] ) );
  CHECK_THAT(  4.77472700e-06 , WithinRel( distributions.distributions()[152].cdf().coefficients()[6] ) );
  CHECK_THAT(  3.44900050e-06 , WithinRel( distributions.distributions()[152].cdf().coefficients()[7] ) );
  CHECK( 152 == distributions.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == distributions.interpolants()[0] );
}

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

void verifyNeutronMF4LTT3Chunk( const AngularDistributions& chunk, bool normalise ) {

  CHECK( true == std::holds_alternative< MixedAngularDistributions >( chunk ) );
  decltype(auto) distributions = std::get< MixedAngularDistributions >( chunk );

  CHECK( 51 == distributions.numberPoints() );
  CHECK( 2 == distributions.numberRegions() );
  CHECK( 51 == distributions.grid().size() );
  CHECK( 51 == distributions.distributions().size() );
  CHECK( 2 == distributions.boundaries().size() );
  CHECK( 2 == distributions.interpolants().size() );
  CHECK_THAT( 1e-5 , WithinRel( distributions.grid()[0] ) );
  CHECK_THAT( 1e+5 , WithinRel( distributions.grid()[1] ) );
  CHECK_THAT( 3e+7 , WithinRel( distributions.grid()[35] ) );
  CHECK_THAT( 3e+7 , WithinRel( distributions.grid()[36] ) );
  CHECK_THAT( 16e+7, WithinRel( distributions.grid()[49] ) );
  CHECK_THAT( 20e+7, WithinRel( distributions.grid()[50] ) );
  CHECK( 35 == distributions.boundaries()[0] );
  CHECK( 50 == distributions.boundaries()[1] );
  CHECK( InterpolationType::LinearLinear == distributions.interpolants()[0] );
  CHECK( InterpolationType::LinearLinear == distributions.interpolants()[1] );

  CHECK( true == std::holds_alternative< LegendreAngularDistributionFunction >( distributions.distributions()[0].pdf() ) );
  CHECK( true == std::holds_alternative< LegendreAngularDistributionFunction >( distributions.distributions()[35].pdf() ) );
  CHECK( true == std::holds_alternative< TabulatedAngularDistributionFunction >( distributions.distributions()[36].pdf() ) );
  CHECK( true == std::holds_alternative< TabulatedAngularDistributionFunction >( distributions.distributions()[50].pdf() ) );

  auto pdf0 = std::get< LegendreAngularDistributionFunction >( distributions.distributions()[0].pdf() );
  auto pdf35 = std::get< LegendreAngularDistributionFunction >( distributions.distributions()[35].pdf() );
  auto pdf36 = std::get< TabulatedAngularDistributionFunction >( distributions.distributions()[36].pdf() );
  auto pdf50 = std::get< TabulatedAngularDistributionFunction >( distributions.distributions()[50].pdf() );

  CHECK(  1 == pdf0.coefficients().size() );
  CHECK( 31 == pdf35.coefficients().size() );
  CHECK_THAT(  0.5        , WithinRel( pdf0.coefficients()[0] ) );
  CHECK_THAT(  0.5        , WithinRel( pdf35.coefficients()[0] ) );
  CHECK_THAT( -1.455580e-9 * 30.5, WithinRel( pdf35.coefficients()[30] ) );

  // the numbers in the tests given below are the values as found in the test
  // file so they need to be normalised. the following values are the scaling
  // factors that need to be applied (calculated by integrating the distributions
  // in excel).
  double normalisation36 = normalise ? 0.99999988111130 : 1.;
  double normalisation50 = normalise ? 1.00000091921303 : 1.;

  CHECK( 91 == pdf36.cosines().size() );
  CHECK( 91 == pdf36.values().size() );
  CHECK(  1 == pdf36.interpolants().size() );
  CHECK(  1 == pdf36.boundaries().size() );
  CHECK( 91 == pdf50.cosines().size() );
  CHECK( 91 == pdf50.values().size() );
  CHECK(  1 == pdf50.interpolants().size() );
  CHECK(  1 == pdf50.boundaries().size() );
  CHECK( 90 == pdf36.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == pdf36.interpolants()[0] );
  CHECK_THAT( -1., WithinRel( pdf36.cosines()[0] ) );
  CHECK_THAT(  1., WithinRel( pdf36.cosines()[90] ) );
  CHECK_THAT( 2.562149e-3 / normalisation36, WithinRel( pdf36.values()[0] ) );
  CHECK_THAT( 1.593952e+1 / normalisation36, WithinRel( pdf36.values()[90] ) );
  CHECK( 90 == pdf50.boundaries()[0] );
  CHECK( InterpolationType::LinearLinear == pdf50.interpolants()[0] );
  CHECK_THAT( -1., WithinRel( pdf50.cosines()[0] ) );
  CHECK_THAT(  1., WithinRel( pdf50.cosines()[90] ) );
  CHECK_THAT( 7.050719e-7 / normalisation50, WithinRel( pdf50.values()[0] ) );
  CHECK_THAT( 7.964481e+1 / normalisation50, WithinRel( pdf50.values()[90] ) );
}