#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./mini_cat filename\n");
        return 1;
    }

    char buffer[1024];
    int fd = open(argv[1], O_RDONLY);

    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    while (1)
    {
        ssize_t n = read(fd, buffer, sizeof(buffer));

        // 파일 끝에 도달
        if (n == 0)
            break;

        // 읽기 오류
        if (n == -1)
        {
            if (errno == EINTR)
                continue;

            perror("read");
            close(fd);
            return 1;
        }

        ssize_t total = 0;

        // 읽은 데이터를 모두 출력
        while (total < n)
        {
            ssize_t w = write(1, buffer + total, n - total);

            if (w == -1)
            {
                if (errno == EINTR)
                    continue;

                perror("write");
                close(fd);
                return 1;
            }

            if (w == 0)
            {
                fprintf(stderr, "Write made no progress\n");
                close(fd);
                return 1;
            }

            total += w;
        }
    }

    close(fd);
    return 0;
}
