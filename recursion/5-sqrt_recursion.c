#include "main.h"

/**
 * sqrt_helper - function that searches for the natural square root of n.
 * @n: original number.
 * @i: current number being tested.
 *
 * Return: natural square root of n, or -1 if none exists.
 */
int sqrt_helper(int n, int i)
{
	if (((long)i * i) == n)
		return (i);

	if (((long)i * i) > n)
		return (-1);

	return (sqrt_helper(n, i + 1));
}

/**
 * _sqrt_recursion - function that returns the natural square root of a number.
 * @n: number to calculate the square root of.
 *
 * Return: natural square root of n, or -1 if none exists.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	if (n == 0)
		return (0);

	return (sqrt_helper(n, 1));
}
