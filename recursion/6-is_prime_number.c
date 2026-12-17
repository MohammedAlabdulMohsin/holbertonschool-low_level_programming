#include "main.h"

int _check_prime(int n, int divisor);

/**
 * is_prime_number - checks if an integer is a prime number
 * @n: integer to check
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);
	return (_check_prime(n, 2));
}

/**
 * _check_prime - recursively tests potential divisors of n
 * @n: integer to check
 * @divisor: current divisor candidate
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int _check_prime(int n, int divisor)
{
	if (divisor > 46340 || divisor * divisor > n)
		return (1);
	if (n % divisor == 0)
		return (0);
	return (_check_prime(n, divisor + 1));
}
