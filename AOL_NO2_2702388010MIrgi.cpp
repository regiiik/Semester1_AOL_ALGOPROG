#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

int total = 0;

struct DB
{
	char location[1000];
	char city[1000];
	int price;
	int rooms;
	int bathrooms;
	int carparks;
	char type[1000];
	char furnish[1000];
} data[3940], 
sortedData[3940];
//berfungsi untuk membuka dan scan isi dari file
void openFile()
{
	FILE *fp;
	fp = fopen("file.csv", "r");
	if (fp == NULL) 
	{
	    perror("Error opening file");
	    return;
	}
	fscanf(fp, "%*[^\n]\n");
	while(!feof(fp))
	{
		fscanf(fp, "%[^,],%[^,],%d,%d,%d,%d,%[^,],%[^\n]\n", 
		&data[total].location, 
		&data[total].city, 
		&data[total].price, 
		&data[total].rooms, 
		&data[total].bathrooms, 
		&data[total].carparks, 
		&data[total].type, 
		&data[total].furnish);
		total++;
	}
	fclose(fp);
}
// Berfungsi untuk mendisplaykan data yang terdapat dalam file beserta jumlah baris yang di inginkan oleh user
void displayData(){
	int row;
	puts("-----------------------------------");
	do {
	printf("Number of rows: "); scanf("%d", &row); getchar();
	if (row < 0) {
		system("cls");
		puts("------------------------------------");

		printf(" Enter number of rows.\n");
		puts("------------------------------------");
		}
	} while (row < 0);
		if (row > total) {
		row = total;
		}
	system("cls");
	puts("------------------------------------------------------------------------------------------------------------------------------");

	printf("%-26s | %-15s | %-10s | %-10s | %-8s | %-7s | %-12s | %-14s |\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
	puts("------------------------------------------------------------------------------------------------------------------------------");
	for (int j = 0; j < row; j++) 
	{
        printf("%-26s | %-15s | %-10d | %-10d | %-8d | %-7d | %-12s | %-14s |\n", 
		data[j].location, 
		data[j].city, 
		data[j].price, data[j].rooms, 
		data[j].bathrooms, 
		data[j].carparks, 
		data[j].type, 
		data[j].furnish);
    }
    puts("------------------------------------------------------------------------------------------------------------------------------");
}
//berfungsi untuk mengeprint row
void printRow(struct DB datas) 
{
	printf("%-26s | %-15s | %-10d | %-10d | %-8d | %-7d | %-12s | %-14s |\n",
           datas.location, 
		   datas.city, 
		   datas.price, 
		   datas.rooms,
           datas.bathrooms, 
		   datas.carparks, 
		   datas.type, 
		   datas.furnish);
}
//berfungsi untuk mencari data yang di inputkan oleh pengguna dalam file yang terdapat dalam sistem dan menanmpilkanya
void searchData() {
	char column[25], query[25];
	puts("-----------------------------------");

	printf("Please enter the column to search: "); scanf("%s", &column); getchar();
	puts("-----------------------------------");
	printf("Please enter what do you want to search: "); scanf("%s", &query); getchar();
    puts("-----------------------------------");
    bool found = false;
    system("cls");
    printf("Data found!! Here is the table: \n");
    puts("=-----------------------------------------------------------------------------------------------------------------------------");

    printf("%-26s | %-15s | %-10s | %-10s | %-8s | %-7s | %-12s | %-14s |\n", 
	"Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
	puts("-----------------------------------------------------------------------------------------------------------------------------");
    for (int i = 0; i < total; i++) {
        if (strcmpi(column, "location") == 0 && strcmpi(data[i].location, query) == 0)
	    {
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "city") == 0 && strcmpi(data[i].city, query) == 0) 
		{
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "type") == 0 && strcmpi(data[i].type, query) == 0) 
		{
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "furnish") == 0 && strcmpi(data[i].furnish, query) == 0) 
		{
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "carparks") == 0 && data[i].carparks == atoi(query))
		{
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "price") == 0 && data[i].price == atoi(query)) 
		{
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "rooms") == 0 && data[i].rooms == atoi(query)) 
		{
            printRow(data[i]);
            found = true;
        } else if (strcmpi(column, "bathrooms") == 0 && data[i].bathrooms == atoi(query)) 
		{
            printRow(data[i]);
            found = true;
        }
    }
	puts("-----------------------------------------------------------------------------------------------------------------------------");
    if (!found) 
	{
    	system("cls");
    	puts("--------------------");
        puts("Data not found");
        puts("--------------------");

    }
}

//berfungsi untuk mengetahui user ingin mencari apa dalam data di search data
int compare(struct DB a, struct DB b, const char *kolomSort, int order) 
{
    if (strcasecmp(kolomSort, "location") == 0) 
	{
        return order * strcasecmp(a.location, b.location);
    } else if (strcasecmp(kolomSort, "city") == 0) 
	{
        return order * strcasecmp(a.city, b.city);
    } else if (strcasecmp(kolomSort, "price") == 0)
	 {
        return order * (a.price - b.price);
    } else if (strcasecmp(kolomSort, "rooms") == 0) 
	{
        return order * (a.rooms - b.rooms);
    } else if (strcasecmp(kolomSort, "bathrooms") == 0) 
	{
        return order * (a.bathrooms - b.bathrooms);
    } else if (strcasecmp(kolomSort, "carparks") == 0) 
	{
        return order * (a.carparks - b.carparks);
    } else if (strcasecmp(kolomSort, "type") == 0) 
	{
        return order * strcasecmp(a.type, b.type);
    } else if (strcasecmp(kolomSort, "furnish") == 0) 
	{
        return order * strcasecmp(a.furnish, b.furnish);
    } else 
	{
        return 0;
    }
}
//berfungsi untuk mengeprint data yang disimpan dalam array
void printArray(struct DB arr[], int size) 
{
    for (int i = 0; i < 10; i++) 
	{
        printf("%-26s | %-15s | %-10d | %-10d | %-8d | %-7d | %-12s | %-14s |\n",
               arr[i].location, 
			   arr[i].city, 
			   arr[i].price, 
			   arr[i].rooms, 
			   arr[i].bathrooms, 
			   arr[i].carparks,
               arr[i].type, 
			   arr[i].furnish);
    }
}
//void swap untuk quicksort
void swap(struct DB *a, struct DB *b) 
{
	
    struct DB temp = *a;
    *a = *b;
    *b = temp;
}
//void partition unutk quicksort
int partition(struct DB arr[], int low, int high, const char *kolomSort, int order) 
{
    struct DB pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) 
	{
        if (compare(arr[j], pivot, kolomSort, order) <= 0) 
		{
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}
//void untuk sorting dengan menggunakan quick sort
void quickSort(struct DB arr[], int low, int high, const char *kolomSort, int order) 
{
    if (low < high) 
	{
        int pi = partition(arr, low, high, kolomSort, order);
        quickSort(arr, low, pi - 1, kolomSort, order);
        quickSort(arr, pi + 1, high, kolomSort, order);
    }
}

//berfungsi untuk mengsort data seperti yang use inginkan apakah ascending atau descending
void sortData() 
{
    bool found = false;
    char sortBy[25];
	char kolomSort[25];
    puts("-----------------------------------");

    printf("Choose column : ");
    scanf("%s", kolomSort);
    getchar(); 

    puts("-----------------------------------");
    printf("Sort by descending or ascending? ");
    scanf("%s", sortBy);
    getchar();
    puts("----------------------------------");

    if (strcmpi(sortBy, "ascending") == 0 || strcmpi(sortBy, "asc") == 0) 
	{
        printf("Sorting in ascending order based on %s...\n", kolomSort);
        quickSort(data, 0, total - 1, kolomSort, 1);
        found = true;
    } else if (strcmpi(sortBy, "descending") == 0 || strcmpi(sortBy, "des") == 0) 
	{
        printf("Sorting in descending order based on %s...\n", kolomSort);
        quickSort(data, 0, total - 1, kolomSort, -1);
        found = true;
    } 

    if (found) 
	{
        puts("-----------------------------------");


        puts("Here is the table: ");
        puts("-----------------------------------------------------------------------------------------------------------------------------");
        printf("%-26s | %-15s | %-10s | %-10s | %-8s | %-7s | %-12s | %-14s |\n",
               "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
        puts("-----------------------------------------------------------------------------------------------------------------------------");
        printArray(data, total);
        puts("-----------------------------------------------------------------------------------------------------------------------------");
    } else     
	{
        system("cls");
        puts("--------------------");

        puts("Data not Found");
        puts("--------------------");
    }
}
// berfungsi untuk menulis data ke file yang baru serta terdapat countdown untuk mengetahui berapa lama waktu yang diperlukan system untuk melkakukan tugas
int exportfile()
{
	char namaFile[100];
	puts("-----------------------------------");

	printf("File name: "); scanf("%[^\n]", namaFile); getchar();
	puts("-----------------------------------");
	int len = strlen(namaFile);
	strcat(namaFile, ".csv");
	FILE *fp;
	fp = fopen(namaFile, "w");
	
	if (fp == NULL)
	{
		printf("file not found\n");
		return 0;
	}
	fprintf(fp, "%s,%s,%s,%s,%s,%s,%s,%s\n", "Location", "City", "Price", "Room", "Bathroom", "Carpark", "Type", "Furnish");
	
	for (int i=0; i < total; i++)
	{
		sortedData[i]=data[i];
	}
	
	for (int i = 0; i < total; i++) 
	{
        fprintf(fp, "%s,%s,%d,%d,%d,%d,%s,%s\n", 
		sortedData[i].location, 
		sortedData[i].city, 
		sortedData[i].price,
        sortedData[i].rooms, 
		sortedData[i].bathrooms, 
		sortedData[i].carparks, 
		sortedData[i].type, 
		sortedData[i].furnish);
    }
    
    int detik = 5;
    while (detik > 0){
    	int s = detik % 60;
    	printf("\rPlease wait %01ds while your file is being processed.", s);
    	fflush(stdout);
    	clock_t end = clock() + CLOCKS_PER_SEC;
    	while (clock() < end) { }
		detik--;
	}
	printf("\rData successfully written to file %s by the system\n", namaFile);
	puts("-----------------------------------");

	return 1;
}
//main menu of the program
void menu(){
	int pilihan;
	openFile();
	while(pilihan!=5){
		system("cls");
		puts("Choose a number based on what you want to do");
		puts("1. Display data");
		puts("2. Search data");
		puts("3  Sort data");
		puts("4. Export data");
		puts("5. Exit");
		puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
		printf("Your choice: "); scanf("%d", &pilihan); getchar();
		switch(pilihan){
			case 1:
				displayData();
				puts("Press enter to continue"); 
				getchar();
				break;
			case 2:
				searchData();
				puts("Press enter to continue"); 
				getchar();
				break;
			case 3:
				sortData();
                puts("Press enter to continue");
                getchar();
                break;
            case 4:
            	exportfile();
            	puts("Press enter to continue");
                getchar();
                break;
		}		
	}
}

int main()
{
	menu();
}
