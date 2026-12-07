#ifndef NJOY_DRYAD_TABULATEDCROSSSECTION
#define NJOY_DRYAD_TABULATEDCROSSSECTION

// system includes
#include <vector>

// other includes
#include "njoy/constants.hpp"
#include "njoy/dryad/InterpolationType.hpp"
#include "njoy/dryad/MultigroupCrossSection.hpp"
#include "scion/math/InterpolationTable.hpp"

namespace njoy {
namespace dryad {

  /**
   *  @class
   *  @brief A cross section table
   */
  class TabulatedCrossSection :
      protected scion::math::InterpolationTable< double, double > {

    /* constructor */

    /**
     *  @brief Private constructor
     *
     *  @param[in] table   the interpolation table
     */
    TabulatedCrossSection( InterpolationTable< double, double > table ) :
      InterpolationTable( std::move( table ) ) {}

  public:

    /* type aliases */

    using InterpolationTable::XType;
    using InterpolationTable::YType;

    /* constructor */

    /**
     *  @brief Default constructor (for pybind11 purposes only)
     */
    TabulatedCrossSection() = default;

    TabulatedCrossSection( const TabulatedCrossSection& ) = default;
    TabulatedCrossSection( TabulatedCrossSection&& ) = default;

    TabulatedCrossSection& operator=( const TabulatedCrossSection& ) = default;
    TabulatedCrossSection& operator=( TabulatedCrossSection&& ) = default;

    /**
     *  @brief Constructor
     *
     *  @param[in] energies       the energy values
     *  @param[in] values         the cross section values
     *  @param[in] boundaries     the boundaries of the interpolation regions
     *  @param[in] interpolants   the interpolation types of the interpolation regions
     *  @param[in] curate         flag to indicate whether or not to curate the data (default: false)
     *  @param[in] threshold      the optional threshold value (only used for Coulomb penetrability
     *                            interpolation, default: none)
     */
    TabulatedCrossSection( std::vector< double > energies,
                           std::vector< double > values,
                           std::vector< std::size_t > boundaries,
                           std::vector< InterpolationType > interpolants,
                           bool curate = false,
                           std::optional< double > threshold = std::nullopt ) :
      InterpolationTable( std::move( energies ), std::move( values ),
                          std::move( boundaries ), std::move( interpolants ),
                          curate,
                          std::move( threshold ) ) {}

    /**
     *  @brief Constructor using a single interpolation zone
     *
     *  @param[in] energies       the energy values
     *  @param[in] values         the cross section values
     *  @param[in] interpolant    the interpolation type of the data (default lin-lin)
     *  @param[in] curate         flag to indicate whether or not to curate the data (default: false)
     *  @param[in] threshold      the optional threshold value (only used for Coulomb penetrability
     *                            interpolation, default: none)
     */
    TabulatedCrossSection( std::vector< double > energies,
                           std::vector< double > values,
                           InterpolationType interpolant = InterpolationType::LinearLinear,
                           bool curate = false,
                           std::optional< double > threshold = std::nullopt ) :
      InterpolationTable( std::move( energies ), std::move( values ),
                          interpolant, curate,
                          std::move( threshold ) ) {}

    /* methods */

    /**
     *  @brief Return the energy values
     */
    const std::vector< double >& energies() const {

      return this->x();
    }

    /**
     *  @brief Return the cross section values
     */
    const std::vector< double >& values() const {

      return this->y();
    }

    /**
     *  @brief Return the lower energy limit
     */
    double lowerEnergyLimit() const {

      return this->lowerLimit();
    }

    /**
     *  @brief Return the upper energy limit
     */
    double upperEnergyLimit() const {

      return this->upperLimit();
    }

    using InterpolationTable::x;
    using InterpolationTable::y;
    using InterpolationTable::boundaries;
    using InterpolationTable::interpolants;
    using InterpolationTable::numberPoints;
    using InterpolationTable::numberRegions;
    using InterpolationTable::threshold;
    using InterpolationTable::isLinearised;
    using InterpolationTable::isCurated;
    using InterpolationTable::curate;

    using InterpolationTable::operator();
    using InterpolationTable::lowerLimit;
    using InterpolationTable::upperLimit;

    /**
     *  @brief Return a linearised cross section table
     *
     *  @param[in] tolerance   the linearisation tolerance (default: 0.1 %)
     */
    TabulatedCrossSection linearise( double tolerance = constants::linearisation::tolerance ) const {

      using Tolerance = njoy::scion::linearisation::ToleranceConvergence< double, double >;
      auto table = InterpolationTable::linearise( Tolerance( tolerance, constants::linearisation::threshold ) );
      return TabulatedCrossSection( std::move( table ) );
    }

    /**
     *  @brief Return a multigroup cross section table
     *
     *  This currently gives only infinite dilute multigroup cross sections
     *
     *  @param[in] weight       the weight function
     *  @param[in] boundaries   the group boundaries
     */
    template < typename WeightFunction >
    MultigroupCrossSection multigroup( const WeightFunction& weight,
                                       std::vector< double > boundaries ) const {

      std::vector< double > integrals = InterpolationTable::integrate( weight, boundaries );
      for ( std::size_t i = 0; i < integrals.size(); ++i ) {

        integrals[i] /= weight.integral( boundaries[i], boundaries[i+1] );
      }

      return MultigroupCrossSection( std::move( boundaries ), std::move( integrals ) );
    }

    /**
     *  @brief Inplace scalar addition
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection& operator+=( double right ) {

      InterpolationTable::operator+=( right );
      return *this;
    }

    /**
     *  @brief Inplace scalar subtraction
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection& operator-=( double right ) {

      InterpolationTable::operator-=( right );
      return *this;
    }

    /**
     *  @brief Inplace scalar multiplication
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection& operator*=( double right ) {

      InterpolationTable::operator*=( right );
      return *this;
    }

    /**
     *  @brief Inplace scalar division
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection& operator/=( double right ) {

      InterpolationTable::operator/=( right );
      return *this;
    }

    /**
     *  @brief TabulatedCrossSection and scalar addition
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection operator+( double right ) const {

      return InterpolationTable::operator+( right );
    }

    /**
     *  @brief TabulatedCrossSection and scalar subtraction
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection operator-( double right ) const {

      return InterpolationTable::operator-( right );
    }

    /**
     *  @brief TabulatedCrossSection and scalar multiplication
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection operator*( double right ) const {

      return InterpolationTable::operator*( right );
    }

    /**
     *  @brief TabulatedCrossSection and scalar division
     *
     *  @param[in] right    the scalar
     */
    TabulatedCrossSection operator/( double right ) const {

      return InterpolationTable::operator/( right );
    }

    /**
     *  @brief Unary minus
     */
    TabulatedCrossSection operator-() const {

      return InterpolationTable::operator-();
    }

    /**
     *  @brief Inplace TabulatedCrossSection addition
     *
     *  @param[in] right    the table
     */
    TabulatedCrossSection& operator+=( const TabulatedCrossSection& right ) {

      InterpolationTable::operator+=( right );
      return *this;
    }

    /**
     *  @brief Inplace TabulatedCrossSection subtraction
     *
     *  @param[in] right    the table
     */
    TabulatedCrossSection& operator-=( const TabulatedCrossSection& right ) {

      InterpolationTable::operator-=( right );
      return *this;
    }

    /**
     *  @brief TabulatedCrossSection and TabulatedCrossSection addition
     *
     *  @param[in] right    the table
     */
    TabulatedCrossSection operator+( const TabulatedCrossSection& right ) const {

      return InterpolationTable::operator+( right );
    }

    /**
     *  @brief TabulatedCrossSection and TabulatedCrossSection subtraction
     *
     *  @param[in] right    the table
     */
    TabulatedCrossSection operator-( const TabulatedCrossSection& right ) const {

      return InterpolationTable::operator-( right );
    }

    /**
     *  @brief Comparison operator: equal
     *
     *  @param[in] right   the object on the right hand side
     */
    bool operator==( const TabulatedCrossSection& right ) const {

      return InterpolationTable::operator==( right );
    }

    /**
     *  @brief Comparison operator: not equal
     *
     *  @param[in] right   the object on the right hand side
     */
    bool operator!=( const TabulatedCrossSection& right ) const {

      return ! this->operator==( right );
    }
  };

  /**
   *  @brief Scalar and TabulatedCrossSection addition
   *
   *  @param[in] left    the scalar
   *  @param[in] right   the table
   */
  inline TabulatedCrossSection operator+( double left, const TabulatedCrossSection& right ) {

    return right + left;
  }

  /**
   *  @brief Scalar and TabulatedCrossSection subtraction
   *
   *  @param[in] left    the scalar
   *  @param[in] right   the table
   */
  inline TabulatedCrossSection operator-( double left, const TabulatedCrossSection& right ) {

    auto result = -right;
    result += left;
    return result;
  }

  /**
   *  @brief Scalar and TabulatedCrossSection multiplication
   *
   *  @param[in] left    the scalar
   *  @param[in] right   the table
   */
  inline TabulatedCrossSection operator*( double left, const TabulatedCrossSection& right ) {

    return right * left;
  }

} // dryad namespace
} // njoy namespace

#endif
