#include <fstream>
#include <sstream>

#include "extract.hpp"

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
