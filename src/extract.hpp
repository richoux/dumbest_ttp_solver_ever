#pragma once

#include <string>
#include <vector>

void extract_data_from_file( const std::string& filename,
                             int& number_variables,
                             std::vector< std::vector<int> >& distances );
