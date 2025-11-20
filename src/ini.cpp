/**
 * @file ini.hpp
 * @brief A file that defines *.ini dictionaries for C++.
 * @author Sebastian Lau <sebastianlau995 [at] gmail [dot] com>
 **/
/*
    LibIniC++: A C++/C library for *.ini files and dictionaries.
    Copyright (C) 2025 Sebastian Lau <sebastianlau995@gmail.com>
*/


#include "ini.hpp"

namespace inicpp {


IniMap& parseFromFile( const char* filepath ) {
    
}


IniMap& Ini::parseFromFile( const char* filepath ) {
    return inicpp::parseFromFile( filepath );
}


Ini::Ini( const std::string filepath )
    :   IniMap( Ini::parseFromFile(filepath.c_str()) )
{}


} // namespace inicpp
