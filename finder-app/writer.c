#include <stdio.h>
#include <syslog.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
    openlog("writer", LOG_PID, LOG_USER);

    if (argc != 3)
    {
        syslog(LOG_ERR, "Wrong number of arguments");
        closelog();
        return 1;
    }

    char *writefile = argv[1];
    char *writestr = argv[2];

    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    FILE *file = fopen(writefile, "w");

    if (file == NULL)
    {
        syslog(LOG_ERR, "Error opening file: %s", strerror(errno));
        closelog();
        return 1;
    }

    if (fputs(writestr, file) == EOF)
    {
        syslog(LOG_ERR, "Error writing to file: %s", strerror(errno));
        fclose(file);
        closelog();
        return 1;
    }

    if (fclose(file) != 0)
    {
        syslog(LOG_ERR, "Error closing file: %s", strerror(errno));
        closelog();
        return 1;
    }

    closelog();

    return 0;
}