#include "main.h"

/**
 * _strlen_err - computes length of a string
 * @s: string to measure
 *
 * Return: number of bytes before null terminator
 */
static int _strlen_err(const char *s)
{
	int len = 0;

	while (s[len] != '\0')
		len++;
	return (len);
}

/**
 * close_fd - closes a file descriptor and exits with 100 on failure
 * @fd: file descriptor to close
 */
void close_fd(int fd)
{
	char msg[64];
	int i = 0, n = fd, digits = 0;
	char rev[16];

	if (close(fd) != -1)
		return;

	write(STDERR_FILENO, "Error: Can't close fd ", 22);
	if (n == 0)
	{
		msg[i++] = '0';
	}
	else
	{
		if (n < 0)
		{
			msg[i++] = '-';
			n = -n;
		}
		while (n > 0)
		{
			rev[digits++] = (n % 10) + '0';
			n /= 10;
		}
		while (digits > 0)
			msg[i++] = rev[--digits];
	}
	msg[i++] = '\n';
	write(STDERR_FILENO, msg, i);
	exit(100);
}

/**
 * write_all - writes all count bytes to a file descriptor
 * @fd: destination file descriptor
 * @buf: source buffer
 * @count: number of bytes to write
 *
 * Return: 0 on success, or -1 on failure
 */
static int write_all(int fd, const char *buf, ssize_t count)
{
	ssize_t total = 0, w;

	while (total < count)
	{
		w = write(fd, buf + total, count - total);
		if (w <= 0)
			return (-1);
		total += w;
	}
	return (0);
}

/**
 * copy_content - copies bytes from fd_from to fd_to using a 1024-byte buffer
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @from_name: source file path for error reporting
 * @to_name: destination file path for error reporting
 */
static void copy_content(int fd_from, int fd_to,
		const char *from_name, const char *to_name)
{
	ssize_t r_bytes;
	char buf[1024];

	while ((r_bytes = read(fd_from, buf, sizeof(buf))) > 0)
	{
		if (write_all(fd_to, buf, r_bytes) == -1)
		{
			close_fd(fd_from);
			close_fd(fd_to);
			write(STDERR_FILENO, "Error: Can't write to ", 22);
			write(STDERR_FILENO, to_name, _strlen_err(to_name));
			write(STDERR_FILENO, "\n", 1);
			exit(99);
		}
	}
	if (r_bytes == -1)
	{
		close_fd(fd_from);
		close_fd(fd_to);
		write(STDERR_FILENO, "Error: Can't read from file ", 28);
		write(STDERR_FILENO, from_name, _strlen_err(from_name));
		write(STDERR_FILENO, "\n", 1);
		exit(98);
	}
}

/**
 * main - copies the content of a file to another file
 * @ac: argument count
 * @av: argument vector
 *
 * Return: 0 on success
 */
int main(int ac, char **av)
{
	int fd_from, fd_to;

	if (ac != 3)
	{
		write(STDERR_FILENO, "Usage: cp file_from file_to", 28);
		exit(97);
	}
	fd_from = open(av[1], O_RDONLY);
	if (fd_from == -1)
	{
		write(STDERR_FILENO, "Error: Can't read from file ", 28);
		write(STDERR_FILENO, av[1], _strlen_err(av[1]));
		write(STDERR_FILENO, "\n", 1);
		exit(98);
	}
	fd_to = open(av[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		close_fd(fd_from);
		write(STDERR_FILENO, "Error: Can't write to ", 22);
		write(STDERR_FILENO, av[2], _strlen_err(av[2]));
		write(STDERR_FILENO, "\n", 1);
		exit(99);
	}
	copy_content(fd_from, fd_to, av[1], av[2]);
	close_fd(fd_from);
	close_fd(fd_to);
	return (0);
}
