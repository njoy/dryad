"""
Weight functions
"""
from __future__ import annotations
__all__: list[str] = ['ConstantWeightFunction', 'MeanWeightFunction']
class ConstantWeightFunction:
    """
    A weight function w(x) = c
    
    Numerical integration using adaptive Gauss-Lobatto is used for panels
    with Coulomb penetrability interpolation. Because we use adaptive Gauss-Lobatto,
    the relative tolerance given (default of 1e-8) is the targeted relative tolerance.
    In practice the real error can be far smaller.
    
    Parameters
    ----------
        constant : float
            the constant value of the weight function
        tolerance : float, default 1e-8
            the targeted numerical integration tolerance
    """
    def __call__(self, x: float) -> float:
        """
        Evaluate the weight function for a value of x
        
        Parameters
        ----------
            x : float
                the value to be evaluated
        """
    def __init__(self, constant: float = 1.0, tolerance: float = 1e-08) -> None:
        """
        Initialise the constant weight function
        """
    def integral(self, a: float, b: float) -> float:
        """
        Calculate the integral of the weight function over a panel
        
        Parameters
        ----------
            a : float
                the lower boundary
            b : float
                the upper boundary
        """
    @property
    def constant(self) -> float:
        """
        The constant value
        """
    @property
    def tolerance(self) -> float:
        """
        The targeted numerical integration tolerance
        """
class MeanWeightFunction:
    """
    A weight function w(x) = x
    
    Numerical integration using adaptive Gauss-Lobatto is used for panels
    with Coulomb penetrability interpolation. Because we use adaptive Gauss-Lobatto,
    the relative tolerance given (default of 1e-8) is the targeted relative tolerance.
    In practice the real error can be far smaller.
    
    Parameters
    ----------
        tolerance : float, default 1e-8
            the targeted numerical integration tolerance
    """
    def __call__(self, x: float) -> float:
        """
        Evaluate the weight function for a value of x
        
        Parameters
        ----------
            x : float
                the value to be evaluated
        """
    def __init__(self, tolerance: float = 1e-08) -> None:
        """
        Initialise the constant weight function
        """
    def integral(self, a: float, b: float) -> float:
        """
        Calculate the integral of the weight function over a panel
        
        Parameters
        ----------
            a : float
                the lower boundary
            b : float
                the upper boundary
        """
    @property
    def tolerance(self) -> float:
        """
        The targeted numerical integration tolerance
        """
