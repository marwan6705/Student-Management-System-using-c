#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
struct student
{
	int id;
	char name[50];
	int age;
	float gpa ;
};
struct node
{
	struct student data;
	struct node* next;
};
struct node* head=NULL;
//function to get student data
struct student input()
{
	struct student s;
	printf("Enter student ID: ");
	scanf("%d", &s.id);
	while (getchar() != '\n');

	printf("Enter student name: ");
	gets(s.name);

	printf("Enter student age: ");
	scanf("%d", &s.age);
	while (getchar() != '\n');

	printf("Enter student GPA: ");
	scanf("%f", &s.gpa);

	return s;
}

//FIRST FUNCTION TO INSERT NEW NODE
void addStudent(const struct student *const ptr) {
	struct node* current = head;
	while (current != NULL) {
		if (current->data.id == ptr->id) {
			printf("This ID (%d) is already taken.\n", ptr->id);
			return;
		}
		current = current->next;
	}

	struct node* link = (struct node*)malloc(sizeof(struct node));
	if (link == NULL) {
		printf("Memory allocation failed.\n");
		return;
	}

	link->data = *ptr;
	link->next = NULL;
	if (head == NULL) {
		head = link;
	} else {
		current = head;
		while (current->next != NULL) {
			current = current->next;
		}
		current->next = link;
	}
}
//second function to display the data
void displayStudents(void)
{

	if(head==NULL)
	{
		printf("the list is empty !! \n");
		return;
	}
	struct node* current=head;
	printf("THE LIST IS \n");
	while(current!=NULL)
	{
		printf("ID : %d\nNAME : %s\nAGE : %d\nGPA : %f\n"
				,current->data.id ,current->data.name ,current->data.age ,current->data.gpa);
		current=current->next;

	}
}
//This function updates the details of a student with the given ID.
void updateStudent(int id)
{
	if (head == NULL)
	{
		printf("The list is empty!\n");
		return;
	}

	struct node* current = head;

	while (current != NULL)
	{
		if (current->data.id == id)
		{
			printf("Enter the new name:\n");
			scanf(" %[^\n]", current->data.name);

			printf("Enter the new GPA:\n");
			scanf("%f", &current->data.gpa);

			printf("Enter the new age:\n");
			scanf("%d", &current->data.age);
			return;
		}
		current = current->next;
	}

	printf("The student is not found.\n");
}

//This function calculates and returns the average GPA of all students
float calculateAverageGPA(void)
{
	if(head==NULL)
	{
		printf("the list is empty !! \n");
		return 0;
	}
	int count=0;
	float sum=0;
	struct node* current=head;
	while(current!=NULL)
	{
		count++;
		sum+=current->data.gpa;
		current=current->next;

	}
	return sum/count;

}
//This function finds and displays the student with the highest GPA.
void searchHighestGPA(void)
{
	if(head==NULL)
{
	printf("the list is empty !! \n");
	return ;
}
	struct node* current=head;
	struct node* highest_gpa=head;
	while(current!=NULL)
	{
		if (current->data.gpa > highest_gpa->data.gpa)
		{
			highest_gpa = current;
		}
		current = current->next;
	}



printf("The data of the student with highest id : \nID : %d\nNAME : %s\nAGE : %d\nGPA : %f\n"
,highest_gpa->data.id ,highest_gpa->data.name ,highest_gpa->data.age ,highest_gpa->data.gpa);

}
//This function searches for a student by their ID and displays their details if found.
void searchStudentByID(int id)
{
	if (head == NULL)
	{
		printf("The list is empty!\n");
		return;
	}

	struct node* current = head;

	while (current != NULL)
	{
		if (current->data.id == id)
		{
			printf("The data of this student is:\n");
			printf("ID   : %d\n", current->data.id);
			printf("Name : %s\n", current->data.name);
			printf("Age  : %d\n", current->data.age);
			printf("GPA  : %.2f\n", current->data.gpa);
			return;
		}
		current = current->next;
	}
	printf("The student is not found.\n");
}
//This function deletes a student from the linked list by their ID.
void deleteStudent(int id)
{
	if(head==NULL)
	{
		printf("the list is empty !! \n");
		return ;
	}
	struct node* current;
	struct node* previous;
	struct node* delete;
	if((head->data.id)==id)
	{
		delete=head;
		head=head->next;
		free(delete);
		return;
	}
	current=head->next;
	previous=head;
	while(current!=NULL)
	{
		if((current->data.id)==id)
		{
			delete=current;
			current=current->next;
			previous->next=current;
			free(delete);

		}
		else{
		current=current->next;
		previous=previous->next;
		}
	}

}

int main()
{
	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stderr, NULL, _IONBF, 0);
	int choice;
	do {
		printf("===============================================\n");
		printf("1 - Add student\n");
		printf("2 - Display students\n");
		printf("3 - Search by ID\n");
		printf("4 - Update student information\n");
		printf("5 - Delete student\n");
		printf("6 - Calculate average GPA\n");
		printf("7 - Search for student with highest GPA\n");
		printf("8 - Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		printf("===============================================\n");
		switch(choice)
		{
		case 1:
		{
			struct student s=input();
			addStudent(&s);
			break;
		}
		case 2:
		{
			displayStudents();
			break;
		}
		case 3:
		{
			printf("enter the id : \n");
			int id;
			scanf("%d",&id);
			searchStudentByID(id);
			break;
		}
		case 4:
		{
			printf("enter the id : \n");
			int Id;
			scanf("%d",&Id);
			updateStudent(Id);
			break;
		}
		case 5:
		{
			printf("enter the id : \n");
			int ID;
			scanf("%d",&ID);
			deleteStudent(ID);
			break;

		}
		case 6:
		{
			float m=calculateAverageGPA();
			printf("The average GPA is : %f \n",m);
			break;
		}
		case 7:
		{
			searchHighestGPA();
			break;
		}
		case 8:
			printf("Exiting program...\n");
			break;
		default:
			printf("Invalid choice.\n");


		}
	} while (choice != 8);

	return 0;
}

