#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <chrono>

using namespace std::literals::chrono_literals;

void usage( char* name )
{
	std::cout << "Usage: " << name << " INSTANCE_FILE\n";
}

void extract_data_from_file( const std::string& filename,
                             int& number_variables,
                             std::vector< std::vector<int> >& distances )
{
	if( filename != "" )
	{		
		std::ifstream instance_file( filename );
		std::string line;
		std::string number;
		if( instance_file.is_open() )
		{
			std::getline( instance_file, line );
			number_variables = std::stoi( line );

			// get distance matrix
			for( int  i = 0 ; i < number_variables ; ++i )
			{
				distances.emplace_back( std::vector<int>( number_variables ) );
				std::getline( instance_file, line);
				std::stringstream ss( line );
				int j = 0;
				while( ss >> number )
				{
					distances[i][j] = std::stoi( number );
					++j;
				}					
			}
		}
	}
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
