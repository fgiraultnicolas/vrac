#include <stdio.h>
#include <fcntl.h>

int main(int argc, char **argv)
{
	int	fd;

	(void)argc;
	fd = open("./test.txt", O_RDONLY);
	printf("%s", get_next_line(fd));
	return (0);
}
