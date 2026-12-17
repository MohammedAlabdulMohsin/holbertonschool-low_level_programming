#include "main.h"

int _find_sqrt(int n, int guess);

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: target integer
 *
 * Return: natural square root of n, or -1 if none exists
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	return (_find_sqrt(n, 0));
}

/**
 * _find_sqrt - recursively searches for natural square root of n
 * @n: target integer
 * @guess: current candidate root
 *
 * Return: natural square root of n, or -1 if none exists
 */
int _find_sqrt(int n, int guess)
{
	if (guess * guess == n)
		return (guess);
	if (guess > 46340 || guess * guess > n)
		return (-1);
	return (_find_sqrt(n, guess + 1));
}
