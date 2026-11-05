# standard imports
import unittest
import sys

# third party imports

# local imports
from njoy.dryad.weight import ConstantWeightFunction

class Test_ConstantWeightFunction( unittest.TestCase ) :
    """Unit test for the ConstantWeightFunction class."""

    def test_component( self ) :

        chunk = ConstantWeightFunction( constant = 2 )

        self.assertEqual( 2, chunk.constant )

        self.assertEqual( 2, chunk( 1. ) )
        self.assertEqual( 4, chunk.integral( 1., 3. ) )

if __name__ == '__main__' :

    unittest.main()
