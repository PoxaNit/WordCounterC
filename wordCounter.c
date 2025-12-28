#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

void help ()
{
    printf("Usage: wordCounter [--bytes|--words|--lines] <filename>\n");
}

size_t countBytes (int fd)
{
    size_t s = 0;
    size_t temp = 0;
    char buff[100];

    while ((temp = read(fd, buff, sizeof(buff))) != 0)
        s += temp;

    return s;
};

int countLines (int fd)
{
    int rows = 0;
    size_t s;
    char buff[1];

    while ((s = read(fd, buff, sizeof(buff))) != 0)
    {
        if (buff[0] == '\n')
            rows++;
    }

    return rows;
};

int countWords (int fd)
{
    int words = 0;
    size_t s;
    char buff[1];
    int in_word = 0;

    while ((s = read(fd, buff, sizeof(buff))) != 0)
    {
        int tmp = buff[0];

        if ((tmp == 32 || tmp == 9 || tmp == 0 || tmp == 10) && in_word)
        {
            in_word--;
            words++;
        }
        else if (!(tmp == 32 || tmp == 9 || tmp == 0 || tmp == 10) && !in_word)
        {
            in_word++;
        }
    }

    if (in_word)
        words++;

    return words;
};

int main (int argc, char * argv[])
{
    if ((argc < 2) || (argc > 3))
    {
        printf("Usage: wordCounter <filepath>\n");
        return 1;
    }

    int fd;

    if (argc == 3) fd = open(argv[2], O_RDONLY);
    if (argc == 2) fd = open(argv[1], O_RDONLY);

    if (fd == -1)
    {
        help();
        return 1;
    }

    switch (argc)
    {
        case 2:
            printf("%lu", countBytes(fd));
            break;

        case 3:
            if (strcmp(argv[1], "--bytes") == 0)
            {
                printf("%lu", countBytes(fd));
                break;
            }
            else if (strcmp(argv[1], "--lines") == 0)
            {
                printf("%d", countLines(fd));
                break;
            }
            else if (strcmp(argv[1], "--words") == 0)
            {
                printf("%d", countWords(fd));
                break;
            }
            else
            {
                help();
                break;
            }
            break;

        default:
            help();
            break;
    }

    close(fd);
    return 0;
};
