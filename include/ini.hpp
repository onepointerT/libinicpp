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

#include "cdictionary.hpp"
#include "cppmap.hpp"

#include <stdexcept>
#include <string>
#include <string_view>
#include <typeinfo>




namespace inicpp {

using IniVariable = dscpp::DictionaryKey;
using IniMap = dscpp::MMap< std::string, dscpp::DictionaryKey* >;
using IniSection = typename IniMap::submap_t;

IniMap& parse( const struct _dictionary_* cdict );
IniMap& parse( const dscpp::DictionaryC& dict );
IniMap& parse( const std::string filecontent );
IniMap& parseFromFile( const char* filepath );


using file_error = std::out_of_range;

class Ini
    :   public IniMap
{
public:
    static IniMap& parse( const struct _dictionary_* cdict );
    static IniMap& parse( const dscpp::DictionaryC& dict );
    static IniMap& parse( const std::string filecontent );
    static IniMap& parseFromFile( const char* filepath );

    Ini( const std::string filepath );
    Ini( const IniMap& inimap );

    size_t apply( dscpp::DictionaryC& dict );

    class Compact
    {
    protected:
        dscpp::DictionaryC& m_dict;
        
    public:
        Compact( struct _dictionary_* cdict );
        Compact( const IniMap& inimap );

        dscpp::DictionaryC& dict();

        dscpp::DictionaryKey& get_key( const char* section_name, const char* key );
        dscpp::DictionaryKey* get_key_byIndex( const char* section_name, const unsigned int idx );
    };

    Compact& toCompact() const;
    size_t apply( Compact& ini_compact );

    class PerSection
    {
    protected:
        dscpp::DictionaryC& m_dict;

    public:
        PerSection( dscpp::DictionaryC& dict );
        PerSection( struct _dictionary_* cdict );
        PerSection( const IniMap& inimap );

        dscpp::DictionaryC& dict();

        dscpp::Dictionary::Section& get_section( const char* section_key );
        dscpp::DictionaryKey& get_key( const char* section_name, const char* key );
        dscpp::DictionaryKey& get_key( dscpp::Dictionary::Section& dct_section, const char* key );
    };

    PerSection& toPerSection() const;
    size_t apply( PerSection& ini_perSection );

protected:

public:
    static Compact* getFromFile( const char* filepath );
    static PerSection* getFile( const char* filepath );

    static PerSection* transform( Compact& compact_ini );
    static Compact* transformCompact( PerSection& persection_ini );
};

} // namespace inicpp
