/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SF_BATTLEGROUND_MESSAGE_FORMAT_H
#define SF_BATTLEGROUND_MESSAGE_FORMAT_H
#include <string>
namespace BattlegroundMessageFormat
{
    inline std::string ActorNames(std::string const& text,std::string const& source,std::string const& target)
    {
        std::string result;result.reserve(text.size()+source.size()+target.size());
        for(std::size_t i=0;i<text.size();++i)
        {
            if(text[i]=='$' && i+1<text.size())
            {
                if(text[i+1]=='n' && !source.empty()){result+=source;++i;continue;}
                if(text[i+1]=='N' && !target.empty()){result+=target;++i;continue;}
            }
            result+=text[i];
        }
        return result;
    }
}
#endif
