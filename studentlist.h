/* Vanessa Campoe - Assignment6 - Dr. Myers
 * STUDENTLIST.h*/

#ifndef STUDENTLIST_H
#define STUDENTLIST_H

#include <iostream>
using namespace std;

class Student;
class StudentList
{
public:
   	StudentList();		// starts out empty
   	~StudentList();		// cleanup (destructor)

   	bool ImportFile(const char* filename);
   	bool CreateReportFile(const char* filename);
   	void ShowList() const;	// print basic list data

private:
	
	void AddStudent(Student* s);	//dynamically add space to studentlist
	void Resize();			//resize array as needed


	Student** students;		//pointer of Student
	int count;			//total student count
	int capacity;			//array capacity
};
#endif
