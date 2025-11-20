/**
 * @file ini.hpp
 * @brief A file that defines *.ini dictionaries for C++.
 * @author Sebastian Lau <sebastianlau995 [at] gmail [dot] com>
 **/
/*
    LibIniC++: A C++/C library for *.ini files and dictionaries.
    Copyright (C) 2025 Sebastian Lau <sebastianlau995@gmail.com>
*/

#pragma once

extern "C" {
#include "dictionary.h"
#include "ini.h"
}

#include "dictionary.hpp"
#include "cppmap.hpp"

#include <concepts>
#include <string>
#include <string_view>
#include <typeinfo>

//#include <dataclass.hpp>


namespace inicpp {

using IniVariable = dscpp::DictionaryKey;
using IniMap = dscpp::MMap< const std::string, IniVariable* >;

IniMap& parseFromFile( const char* filepath );


class Ini
    :   public IniMap
{
public:
    static IniMap& parseFromFile( const char* filepath );

    Ini( const std::string filepath );

    //using ClassFactory = dscpp::ClassFactory;

    class Compact
    {
    protected:
        ini_t* m_ini;
        dscpp::Dictionary& m_dict;
        
    public:
        Compact();

        dscpp::DictionaryKey& get_key( const char* section_name, const char* key );
        dscpp::DictionaryKey& get_key_byIndex( const char* section_name, const unsigned int idx );
    };

    class PerSection
    {
    protected:
        dscpp::Dictionary& m_dict;

    public:
        PerSection( dscpp::Dictionary& dict );

        dscpp::Dictionary::Section& get_section( const char* key );
        dscpp::DictionaryKey& get_key( const char* section_name, const char* key );
        dscpp::DictionaryKey& get_key( const dscpp::Dictionary::Section& dct_section, const char* key );
    };


    
    /*template< class InheritingClass, class DataType >
        requires dscpp::is_datatype< DataType >::value
    using DataClass = dscpp::DataClass;*/

protected:

public:
    static Compact* getFromFile( const char* filepath );
    static PerSection* getFile( const char* filepath );

    static PerSection* transform( const Compact& compact_ini );
};

} // namespace inicpp
