#include <stdio.h>
#include <string.h>
void edit_line(char* buffer, int current_line) {
   char* line_start = buffer;
   for (int i = 0; i < current_line; i++) {
       line_start = strchr(line_start, '\n');
       if (line_start == NULL) return; // Invalid line
       line_start += 1;
   }

   char* line_end = strchr(line_start, '\n');
   if (line_end == NULL) line_end = buffer + strlen(buffer); // Last line without \n

   char saved[1024] = {0};
   strcpy(saved, line_end); // Save the rest including \n or end

   // Improved input: Read full line with spaces
   printf("Enter new content for line %d (end with ENTER):\n", current_line);
   fgets(line_start, 1024 - (line_start - buffer), stdin);
 // Remove trailing \n from fgets
   size_t len = strlen(line_start);
   if (len > 0 && line_start[len - 1] == '\n') {
       line_start[len - 1] = '\0';
   }

   // Append a \n if it was a proper line
   strcat(line_start, "\n");
  
   // Append the saved part
   strcat(line_start + strlen(line_start), saved);
}



int main(int argc, char** argv) {
   if (argc < 2) {
       printf("Usage: %s <filename>\n", argv[0]);
       return 1;
   }
   FILE* f = fopen(argv[1], "r");
   if (f == NULL) {
       printf("Error opening file.\n");
       return 1;
   }

   char buffer[1024] = {0};
   fread(buffer, 1, 1023, f); // Safer read
   fclose(f);

   // Creative extra feature: Numbered lines display and multi-edit loop with quit option

   while (1) {
       // Display contents with line numbers
       printf("\nContents (with line numbers):\n");
       char* line = buffer;
       int line_num = 0;
       while (line && *line) {
           char* next = strchr(line, '\n');
           if (next) *next = '\0'; // Temporarily null for printf
           printf("%d: %s\n", line_num++, line);
           if (next) {
               *next = '\n';
               line = next + 1;
           } else {
               break;
           }
       }
       printf("\nEnter line number to edit (0-based, or -1 to save and exit): ");
       int current_line;
       scanf("%d", &current_line);
       getchar(); // Consume newline after scanf

       if (current_line == -1) break;
       if (current_line < 0 || current_line >= line_num) {
           printf("Invalid line number. Try again.\n");
           continue;
       }
       edit_line(buffer, current_line);
   }

   f = fopen(argv[1], "w");
   if (f) {
       fwrite(buffer, 1, strlen(buffer), f);
       fclose(f);
       printf("File saved successfully.\n");
   } else {
       printf("Error saving file.\n");
   }
   return 0;
}
