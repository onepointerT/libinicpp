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

#include "dictionary.h"
#include "dictionary.hpp"
#include "dictionary_compat.h"

extern "C" {
#include "iniparser.h"
}

#include <cstdio>

namespace inicpp {

IniMap& parse( const struct _dictionary_* cdict ) {
    IniMap& inimap = *new IniMap();

    for ( unsigned int d = 0; d < cdict->n; d++ ) {
        const char* secname = dictionary_key_getsec( cdict->key[d] );
        if ( ! inimap.contains(secname) ) {
            inimap[secname] = new IniMap::submap_t();
        }

        const char* keyname = dictionary_key_getkey( cdict->key[d] );
        const char* value = cdict->val[d];
        ((*(inimap[secname]))[keyname]) = new dscpp::DictionaryKey(keyname, value);
    }

    return inimap;
}

IniMap& parse( const dscpp::DictionaryC& dict ) {
    return inicpp::parse( (struct _dictionary_*) &dict );
}

IniMap& parse( const std::string filecontent ) {
    // TODO
}

IniMap& parseFromFile( const char* filepath ) {

    FILE* file = fopen( filepath, "r" );
    if ( file == NULL ) throw new inicpp::file_error("Could not read '" + (std::string) filepath + "'.");

    const dictionary* dict = iniparser_load_file( file, filepath );

    return inicpp::parse( dict );
}



IniMap& Ini::parse( const struct _dictionary_* cdict ) {
    return inicpp::parse(cdict);
}

IniMap& Ini::parse( const dscpp::DictionaryC& dict ) {
    return inicpp::parse(dict);
}

IniMap& Ini::parse( const std::string filecontent ) {
    return inicpp::parse(filecontent);
}

IniMap& Ini::parseFromFile( const char* filepath ) {
    return inicpp::parseFromFile( filepath );
}


Ini::Ini( const std::string filepath )
    :   IniMap( Ini::parseFromFile(filepath.c_str()) )
{}

Ini::Ini( const IniMap& inimap )
    :   IniMap( inimap )
{}

size_t Ini::apply( dscpp::DictionaryC& dict ) {
    size_t updated = 0;

    for ( typename dscpp::DictionaryC::const_iterator mi = dict.cbegin()
        ; mi != dict.cend(); ++mi
    ) {
        std::string secname = mi->first;

        while ( mi->second != nullptr ) {
            for ( typename dscpp::DictionaryC::kmap_t::const_iterator sec = mi->second->cbegin()
                ; sec != mi->second->cend(); ++sec
            ) {
                IniSection::Value& val = IniSection::getValue( sec );
                if ( val.value() != (*mi->second)[val.key()] ) {
                    mi->second->apply( val );
                    ++updated;
                }
            }
        }
    }

    return updated;
}

Ini::Compact::Compact( struct _dictionary_* cdict )
    :   m_dict( *new dscpp::DictionaryC(cdict) )
{}

Ini::Compact::Compact( const IniMap& inimap )
    :   m_dict( *new dscpp::DictionaryC( dictionary_new(inimap.size()*2) ) )
{
    for ( typename IniMap::const_iterator sit : { inimap.cbegin(), inimap.cend() } ) {
        std::string secname = sit->first;

        for ( typename IniSection::const_iterator it : { sit->second->cbegin(), sit->second->cend() } ) {
            std::string keyname = it->first;
            std::string value = it->second->data();

            this->m_dict << std::pair{ std::pair{secname, keyname}, value };
        }
    }
}

dscpp::DictionaryC& Ini::Compact::dict() {
    return this->m_dict;
}

dscpp::DictionaryKey& Ini::Compact::get_key( const char* section_name, const char* key ) {
    const char* keystr = dictionary_key_make( section_name, key );
    return *((*(m_dict( section_name, *new dscpp::Dictionary::Section( *new dscpp::Dictionary::kmap_t(), section_name ) )
                .value()))( key ).value());
}

dscpp::DictionaryKey* Ini::Compact::get_key_byIndex( const char* section_name, const unsigned int idx ) {
    IniSection* inisec = m_dict[section_name];
    if ( inisec == nullptr ) return nullptr;
    else if ( idx < inisec->size() ) return inisec->atPos( idx )->second;
    else return 0;
}



Ini::Compact& Ini::toCompact() const {
    return *new Ini::Compact( *this );
}

size_t Ini::apply( Ini::Compact& ini_compact ) {
    return this->apply( ini_compact.dict() );
}


Ini::PerSection::PerSection( dscpp::DictionaryC& dict )
    :   m_dict( dict )
{}

Ini::PerSection::PerSection( struct _dictionary_* cdict )
    :   m_dict( *new dscpp::DictionaryC(cdict) )
{}

Ini::PerSection::PerSection( const IniMap& inimap )
    :   m_dict( *new dscpp::DictionaryC( dictionary_new(inimap.size()*2) ) )
{
    for ( typename IniMap::const_iterator sit : { inimap.cbegin(), inimap.cend() } ) {
        std::string secname = sit->first;

        for ( typename IniSection::const_iterator it : { sit->second->cbegin(), sit->second->cend() } ) {
            std::string keyname = it->first;
            std::string value = it->second->data();

            this->m_dict << std::pair{ std::pair{secname, keyname}, value };
        }
    }
}

dscpp::DictionaryC& Ini::PerSection::dict() {
    return this->m_dict;
}

dscpp::Dictionary::Section& Ini::PerSection::get_section( const char* section_key ) {
    return m_dict.section( section_key );
}

dscpp::DictionaryKey& Ini::PerSection::get_key( const char* section_name, const char* key ) {
    dscpp::Dictionary::Section& section = this->get_section( section_name );
    return this->get_key( section, key );
}

dscpp::DictionaryKey& Ini::PerSection::get_key( dscpp::Dictionary::Section& dct_section, const char* key ) {
    return dct_section(key);//, new dscpp::DictionaryKey(key, ""));
}




Ini::PerSection& Ini::toPerSection() const {
    return *new Ini::PerSection( *this );
}

size_t Ini::apply( Ini::PerSection& ini_perSection ) {
    return this->apply( ini_perSection.dict() );
}


Ini::Compact* Ini::getFromFile( const char* filepath ) {
    return new Ini::Compact( Ini::parseFromFile(filepath) );
}

Ini::PerSection* Ini::getFile( const char* filepath ) {
    return new Ini::PerSection( Ini::parseFromFile(filepath) );
}

Ini::PerSection* Ini::transform( Ini::Compact& compact_ini ) {
    return new Ini::PerSection( compact_ini.dict() );
}

Ini::Compact* Ini::transformCompact( Ini::PerSection& persection_ini ) {
    return new Ini::Compact( persection_ini.dict() );
}

} // namespace inicpp
