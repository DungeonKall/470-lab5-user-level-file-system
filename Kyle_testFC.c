#include "Kyle_libFC.h"

void displayMenu()
{
    printf("\nlibFS menu\n");
    printf("1. create file\n");
    printf("2. open and write introduction\n");
    printf("3. open and read file\n");
    printf("4. delete file\n");
    printf("5. exit\n");
    printf("choose an option (type number then press enter): ");
}

int main()
{
    const char *filename = "Kyle_Introduction.txt";

    const char *introText =
        "Hello, my name is Kyle Nolan. I am a computer science student learning how file systems work through this lab. "
        "This project is helping me understand how files can be created, opened, written to, read from, and deleted using a custom library.\n\n"
        "I am passionate about theatre and storytelling and my favorite hobbies include playing table top RPGs, board games and card games. "
        "In the summer I hope to start my journey in game development by making small, fun demos of some ideas for games I've had and maybe connect with other people who have a passion for making games.\n";

    int choice;
    FSFile *file = NULL;
    char buffer[MAX_BUFFER];

    do
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("invalid input. please enter a number.\n");

            while (getchar() != '\n')
            {
                ;
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                if (fileCreate(filename) == 0)
                {
                    printf("file '%s' created successfully.\n", filename);
                }
                else
                {
                    printf("failed to create file.\n");
                }
                break;

            case 2:
                file = fileOpen(filename, "w");

                if (file != NULL)
                {
                    printf("file '%s' opened successfully for writing.\n", filename);

                    if (fileWrite(file, introText) == 0)
                    {
                        printf("introduction written successfully.\n");
                    }
                    else
                    {
                        printf("failed to write introduction.\n");
                    }

                    if (fileClose(file) == 0)
                    {
                        printf("file closed successfully after writing.\n");
                    }
                    else
                    {
                        printf("failed to close file after writing.\n");
                    }
                }
                else
                {
                    printf("failed to open file for writing.\n");
                }
                break;

            case 3:
                file = fileOpen(filename, "r");

                if (file != NULL)
                {
                    printf("file '%s' opened successfully for reading.\n", filename);

                    int bytes = fileRead(file, buffer, sizeof(buffer));

                    if (bytes >= 0)
                    {
                        printf("\n----- file contents -----\n");
                        printf("%s", buffer);
                        printf("-------------------------\n");
                    }
                    else
                    {
                        printf("failed to read file.\n");
                    }

                    if (fileClose(file) == 0)
                    {
                        printf("file closed successfully after reading.\n");
                    }
                    else
                    {
                        printf("failed to close file after reading.\n");
                    }
                }
                else
                {
                    printf("failed to open file for reading.\n");
                }
                break;

            case 4:
                if (fileDelete(filename) == 0)
                {
                    printf("file '%s' deleted successfully.\n", filename);
                }
                else
                {
                    printf("failed to delete file.\n");
                }
                break;

            case 5:
                printf("program exited.\n");
                break;

            default:
                printf("invalid option. please choose 1-5.\n");
        }

    } while (choice != 5);

    return 0;
}
