// If you change anything in this file, your changes will be ignored 
// in your homework submission.
// Chekout TEST_F functions below to learn what is being tested.
#include <gtest/gtest.h>
// #include "../code_1/<HEADER FILE>.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <cmath>
#include <array>
#include <vector>
#include "test_helpers.hpp"

using namespace std;

class test_x : public ::testing::Test {
protected:
	// This function runs only once before any TEST_F function
	static void SetUpTestCase(){
		std::ofstream outgrade("./total_grade.txt");
		if(outgrade.is_open()){
			outgrade.clear();
			outgrade << (int)0;
			outgrade.close();
		}
	}

	// This function runs after all TEST_F functions have been executed
	static void TearDownTestCase(){
		std::ofstream outgrade("./total_grade.txt");
		if(outgrade.is_open()){
			outgrade.clear();
			outgrade << (int)std::ceil(100*total_grade/max_grade);
			outgrade.close();
			std::cout << "Total Grade is : " << (int)std::ceil(100*total_grade/max_grade) << std::endl;
		}
	}

	void add_points_to_grade(double points){
		if(!::testing::Test::HasFailure()){
			total_grade += points;
		}
	}

	// this function runs before every TEST_F function
	void SetUp() override {}

	// this function runs after every TEST_F function
	void TearDown() override {
		std::ofstream outgrade("./total_grade.txt");
		if(outgrade.is_open()){
			outgrade.clear();
			outgrade << (int)std::ceil(100*total_grade/max_grade);
			outgrade.close();
		}
	}
	
	static double total_grade;
	static double max_grade;
};

double test_x::total_grade = 0;
double test_x::max_grade = 100;



/////////////////////////////////////////
// Tests start here
/////////////////////////////////////////

TEST_F(test_x, TestInsert){
    
    
    string result;
    string expected;
       
    int len = 5;
    
    string commits[] = {"computer", "science", "fun", "difficult", "science"};
    int tabSize = 5;
    
    result = test_insert(commits, len, tabSize);
    
    expected = "0|| science(1,4,)\n1|| \n2|| \n3|| \n4|| difficult(3,)-->fun(2,)-->computer(0,)\n";
    
    ASSERT_EQ(expected, result);
    add_points_to_grade(6);
    
    
    //My own test cases
    
    
    string commits1[] = {"calculus", "ethics", "physics", "engineering", "time"};
    
    result = test_insert(commits1, len, tabSize);
    
    expected = "0|| ethics(1,)-->calculus(0,)\n1|| time(4,)-->physics(2,)\n2|| \n3|| engineering(3,)\n4|| \n";
    ASSERT_EQ(expected, result);
    add_points_to_grade(12);
    
    string commits2[] = {"pasta", "popcorn", "chips", "pizza", "chocolate"};
    
    result = test_insert(commits2, len, tabSize);
    
    expected = "0|| chips(2,)\n1|| chocolate(4,)\n2|| pasta(0,)\n3|| pizza(3,)\n4|| popcorn(1,)\n";
    ASSERT_EQ(expected, result);
    add_points_to_grade(12);
    
    string commits3[] = {};
    int len1 = 0;
    
    result = test_insert(commits3, len1, tabSize);
    
    expected = "0|| \n1|| \n2|| \n3|| \n4|| \n";
    ASSERT_EQ(expected, result);
    add_points_to_grade(10);
    
    string commits4[] = {"computer", "difficult", "fun", "popcorn", "movies"};
    
    result = test_insert(commits4, len, tabSize);
    
    expected = "0|| \n1|| \n2|| \n3|| \n4|| movies(4,)-->popcorn(3,)-->fun(2,)-->difficult(1,)-->computer(0,)\n";
    ASSERT_EQ(expected, result);
    add_points_to_grade(10);
    

}


// Test function for hash search
TEST_F(test_x, TestSearch) {
    
    string result;
    string expected;
    
    int len = 5;
    int tabSize = 5;
    
    
    string commits[] = {"computer", "science", "fun", "difficult", "science"};
    string keySearch = "science";
    
    result = test_search(commits, len, tabSize, keySearch);
    
    expected = "Commits with key science: 1,4,\n";
    
    ASSERT_EQ(expected, result);
    add_points_to_grade(15);
    
    
    string commits1[] = {"computer", "difficult", "fun", "popcorn", "movies"};
    string keySearch1 = "computer";
    
    result = test_search(commits1, len, tabSize, keySearch1);
    
    expected = "Commits with key computer: 0,\n";
    
    ASSERT_EQ(expected, result);
    add_points_to_grade(15);
    
    
    string commits2[] = {"pasta", "popcorn", "chips", "pizza", "chocolate"};
    string keySearch2 = "ethics";
    
    result = test_search(commits2, len, tabSize, keySearch2);
    
    expected = "Search key not found\n";
    
    ASSERT_EQ(expected, result);
    add_points_to_grade(10);
    
    string commits3[] = {};
    string keySearch3 = "science";
    int len1 = 0;
    
    result = test_search(commits3, len1, tabSize, keySearch3);
    
    expected = "Search key not found\n";
    
    ASSERT_EQ(expected, result);
    add_points_to_grade(10);
    
    

}

//Completed
