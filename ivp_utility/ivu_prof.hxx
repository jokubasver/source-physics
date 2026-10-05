// IVP profiling zones (Tracy, with the engine's waf --tracy).
//
// IVP is built without the engine's headers, so the zones go through two
// plain functions that vphysics defines (vphysics/main.cpp) and forwards to
// tier0's Tracy bridge. Without TRACY_ENABLE the zones compile to nothing.

#ifndef _IVU_PROF_INCLUDED
#define _IVU_PROF_INCLUDED

#ifdef TRACY_ENABLE

#include <stdint.h>

// Laid out as Tracy's source location record (must stay valid: a static).
struct IVP_Prof_Location {
    const char *name;
    const char *function;
    const char *file;
    uint32_t line;
    uint32_t color;
};

extern "C" uint64_t IVP_Prof_Zone_Begin( const IVP_Prof_Location *location );
extern "C" void IVP_Prof_Zone_End( uint64_t zone );

class IVP_Prof_Zone {
public:
    explicit IVP_Prof_Zone( const IVP_Prof_Location *location ) : zone( IVP_Prof_Zone_Begin( location ) ) {}
    ~IVP_Prof_Zone() { IVP_Prof_Zone_End( zone ); }
private:
    IVP_Prof_Zone( const IVP_Prof_Zone & );
    IVP_Prof_Zone &operator=( const IVP_Prof_Zone & );
    uint64_t zone;
};

#define IVP_PROF_CAT_( a, b ) a##b
#define IVP_PROF_CAT( a, b ) IVP_PROF_CAT_( a, b )

// A zone from here to the end of the scope; name is a string literal.
#define IVP_PROF_ZONE( name ) \
    static const IVP_Prof_Location IVP_PROF_CAT( ivp_prof_location_, __LINE__ ) = { name, __FUNCTION__, __FILE__, (uint32_t)__LINE__, 0 }; \
    IVP_Prof_Zone IVP_PROF_CAT( ivp_prof_zone_, __LINE__ )( &IVP_PROF_CAT( ivp_prof_location_, __LINE__ ) )

#else

#define IVP_PROF_ZONE( name )

#endif

#endif // _IVU_PROF_INCLUDED
