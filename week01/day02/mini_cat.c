#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
	if(argc != 2) {
		printf("Usage: ./mini-cat filename\n");
		return 1;
	}

	char buffer[1024];
	int fd;
	ssize_t n;

	fd = open(argv[1], O_RDONLY);
	if(fd == -1) {
		perror("open");
		return 1;
	}

	while((n = read(fd, buffer, sizeof(buffer))) > 0 ) {
		write(1, buffer, n);
	}

	if(n == -1){
		perror("read");
		close(fd);
		return 1;
	}

	close(fd);

	return 0;
}
