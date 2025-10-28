#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>

void parse(char *folder_path, unsigned int depth)
{
  DIR *dir; 
  struct dirent *entry;

  // opendir takes a STRING to the path of folder and returns a DIR
  if (!(dir = opendir(folder_path)))//FILE *f=fopen(file_path, mode, perms);
      return;

  // readdir can keep running on a DIR untill it reaches NULL, and always returns a direntry
  while ((entry = readdir(dir)) != NULL) 
  {
    // entry->d_type is the filetype, ->d_name is the name of the file
    // https://man7.org/linux/man-pages/man3/readdir.3.html
    if (entry->d_type == DT_DIR) 
    {
      char path[512];
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        continue;
      
      // prints out name of subdirectory with 2 space indentation
      // printf("%2s[%s]\n", "", entry->d_name); - we will handle indentation ourselves
      
      // print indentation
      unsigned int indent = depth * 2;
      while(indent) {
      	printf(" ");
	indent--;
      }

      // print without indendation
      printf("[%s]\n", entry->d_name);

      // path: empty
      // folder_path: the current folder
      // entry->d_name: the name of another directory, within folder_path
      
      snprintf(path, sizeof(path), "%s/%s", folder_path, entry->d_name); //check lstat(file,&fileStat)?
      
      // path: a new path, pointing to the "entry" folder

      parse(path, depth+1); // recurse into the new folder
    } 
    else //if (entry->d_type == DT_REG) DT_LNK (FOR LINKS)
    {
      // printf("%2s- %s\n", "", entry->d_name);
      
      // get filepath
      char* filepath = malloc(strlen(folder_path) + strlen(entry->d_name) + 2);
      strcpy(filepath, folder_path);
      strcat(filepath, "/");
      strcat(filepath, entry->d_name);
      
      // get file data
      struct stat file_data;
      if(lstat(filepath, &file_data) != 0){
      	puts("Error reading file data");
	return;
      }

      // print indentation
      unsigned int indent = depth * 2;
      while(indent) {
      	printf(" ");
	indent--;
      }

      // print without indendation
      printf("- %s %s %s\n", entry->d_name, getpwuid(file_data.st_uid)->pw_name, getgrgid(file_data.st_gid)->gr_name);
    }
  }
  closedir(dir);
}


int main(int argc, char *argv[]) 
{
  if (argc != 2)
  {
    printf("Usage: <exec> <folder>\n");
    return 1;
  }
  
  parse(argv[1], 0);
  return 0;
}
