#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <chrono>

#include "extract.hpp"

using namespace std::literals::chrono_literals;

void usage( char* name )
{
	std::cout << "Usage: " << name << " INSTANCE_FILE\n";
}

///////////////////////

int main( int argc, char **argv )
{
	if( argc != 2 )
	{
		usage(argv[0]);
		return EXIT_FAILURE;
	}

	std::string filename( argv[1] );
	int number_variables;
	std::vector< std::vector<int> > distances;
	extract_data_from_file( filename, number_variables, distances );

	std::cout << "Distances:\n";
	for( int  i = 0 ; i < number_variables ; ++i )
	{
		for( int  j = 0 ; j < number_variables ; ++j )
			std::cout << std::setw(6) << distances[i][j];
		std::cout << std::endl;
	}
	
	return EXIT_SUCCESS;
}
