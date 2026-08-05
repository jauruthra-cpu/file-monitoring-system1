#include <stdio.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/md5.h>
#define MAX 10 
#define BUF_SIZE 1024
typedef struct fileinfo
{
    int exists;
    time_t time;
    off_t size;
    char md5[33];
} fileinfo;
FILE *log_file;  
void calculate_md5(const char *filename, char *output)
{
    unsigned char c[MD5_DIGEST_LENGTH];
    unsigned char data[BUF_SIZE];
    MD5_CTX md;
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        strcpy(output, "ERROR");
        return;
    }
    MD5_Init(&md);
    int bytes;
    while ((bytes = fread(data, 1, BUF_SIZE, fp)) != 0)
    {
        MD5_Update(&md, data, bytes);
    }
    MD5_Final(c, &md);
    fclose(fp);
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++)
        sprintf(&output[i * 2], "%02x", c[i]);
    output[32] = '\0';
}
void print_added_content(const char *filename, off_t old_size)
{
    FILE *fp2 = fopen(filename, "r");
    if (fp2 == NULL)
        return;
    fseek(fp2, old_size, SEEK_SET);
    char buffer[1024];
    size_t bytes;
    fprintf(log_file, "\nNewly Added Content....TRYING TO LEARN PR PROCESSS:\n");
    while ((bytes = fread(buffer, 1, sizeof(buffer) - 1, fp2)) > 0)
    {
        buffer[bytes] = '\0';
        fprintf(log_file, "%s", buffer);
    }

    fclose(fp2);
}
void get_fileinfo(char *filename, fileinfo *info)
{
    struct stat temp;
    if (stat(filename, &temp) == -1)
    {
        info->exists = 0;
        return;
    }

    info->exists = 1;
    info->size = temp.st_size;
    info->time = temp.st_mtime;
    calculate_md5(filename, info->md5);
}

int main()
{
    setenv("TZ", "Asia/Kolkata", 1);
    tzset();
    int n;
    fileinfo previous[MAX], current[MAX];
    char filename[MAX][100];
    log_file = fopen("monitor.log", "a");
    if (log_file == NULL)
    {
        printf("Error creating log file\n");
        printf("trying second update for pr");
	return 1;
    }
   
    printf("Enter the no.of files: ");
    scanf("%d", &n);
    getchar();
    for (int i = 0; i < n; i++)
    {
        printf("Enter the file to monitor: ");
        fgets(filename[i], sizeof(filename[i]), stdin);
        filename[i][strcspn(filename[i], "\n")] = '\0';
    }
    for (int i = 0; i < n; i++)
    {
        get_fileinfo(filename[i], &previous[i]);
        if (previous[i].exists == 0)
        {
            fprintf(log_file, "File %d not found!\n", i + 1);
            return 1;
        }
    }
    fprintf(log_file, "File monitoring started...\n");
    
    while (1)
    {
        for (int i = 0; i < n; i++)
        {
            get_fileinfo(filename[i], &current[i]);
            if (current[i].exists == 0 && previous[i].exists == 1)
            {
            
                fprintf(log_file, "File %d deleted!\n", i + 1);
                previous[i].exists = 0;
                continue;
                }
            
            if (current[i].time != previous[i].time)
            {
                fprintf(log_file, "\nFile %d modified!\n", i + 1);
                struct tm *tm_info = localtime(&current[i].time);
                char buffer[100];
                strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
                fprintf(log_file, "Last modified time: %s\n", buffer);
            }

            if (current[i].size > previous[i].size)
            {
               
                print_added_content(filename[i], previous[i].size);
            }

            if (strcmp(current[i].md5, previous[i].md5) != 0)
            {
                fprintf(log_file, "File %d MD5 mismatch\n", i + 1);
                fprintf(log_file, "Old MD5: %s\n", previous[i].md5);
                fprintf(log_file, "New MD5: %s\n", current[i].md5);
            }

            previous[i] = current[i];
        }

        fflush(log_file); 
        sleep(5);}
    
    fclose(log_file);
    return 0;
    }   
    
