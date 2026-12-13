#include "main.h"

/**
 * prime_helper - function that searches for divisors of n.
 * @n: original number.
 * @i: current divisor being tested.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int prime_helper(int n, int i)
{
	if (((long)i * i) > n)
		return (1);
	if ((n % i) == 0)
		return (0);
	return (prime_helper(n, i + 1));
}

/**
 * is_prime_number - function that determines if a number is prime.
 * @n: number to be tested.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (prime_helper(n, 2));
}
