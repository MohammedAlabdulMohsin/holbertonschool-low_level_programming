#include "main.h"

/**
 * close_fd - closes a file descriptor, exits with 100 on failure
 * @fd: file descriptor to close
 */
static void close_fd(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * write_all - writes all count bytes to a file descriptor
 * @fd: destination file descriptor
 * @buf: source buffer
 * @count: number of bytes to write
 *
 * Return: 0 on success, -1 on failure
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
 * copy_content - copies fd_from to fd_to, 1024 bytes at a time
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @from: source file name
 * @to: destination file name
 */
static void copy_content(int fd_from, int fd_to, char *from, char *to)
{
	ssize_t r;
	char buf[1024];

	while ((r = read(fd_from, buf, sizeof(buf))) > 0)
	{
		if (write_all(fd_to, buf, r) == -1)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", to);
			close_fd(fd_from);
			close_fd(fd_to);
			exit(99);
		}
	}
	if (r == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", from);
		close_fd(fd_from);
		close_fd(fd_to);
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
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	fd_from = open(av[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", av[1]);
		exit(98);
	}
	fd_to = open(av[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", av[2]);
		close_fd(fd_from);
		exit(99);
	}
	copy_content(fd_from, fd_to, av[1], av[2]);
	close_fd(fd_from);
	close_fd(fd_to);
	return (0);
}

