# standard imports
import unittest
import sys

# third party imports

# local imports
from njoy.dryad.weight import MeanWeightFunction

class Test_MeanWeightFunction( unittest.TestCase ) :
    """Unit test for the MeanWeightFunction class."""

    def test_component( self ) :

        chunk = MeanWeightFunction()

        self.assertEqual( 1e-8, chunk.tolerance )

        self.assertEqual( 2, chunk( 2. ) )
        self.assertEqual( 4, chunk.integral( 1., 3. ) )

if __name__ == '__main__' :

    unittest.main()
