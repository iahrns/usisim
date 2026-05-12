#ifndef _TM
#define _TM

#include "usisim.h"
#include <string>
#include <map>
#include <stdarg.h>

using namespace USI;
using namespace Components;
using namespace Utilities;

std::map<int, FILE*> file_map;

TComponentResult TestLog(const TLogLevel severity,const TComponentID cid,const TString message)
{
    if (severity == DEBUGLVL)
    {
        printf("[DEBUG, %d] %s\n",cid,message);
    }
    else if (severity == INFOLVL)
    {
        printf("[INFO, %d] %s\n",cid,message);
    }
    else if (severity == WARNLVL)
    {
        printf("[WARNING, %d] %s\n",cid,message);
    }
    else if (severity == ERRORLVL)
    {
        printf("[ERROR, %d] %s\n",cid,message);
    }
    fflush(stdout);
    return TComponentResult::SUCCESS;
}

TFileHandle OpenFile(const TString filepath,const TString filetype)
{
    FILE *fp = fopen(filepath,filetype);
    if (fp)
    {
        int handle = file_map.size()+1;
        file_map[handle] = fp;
        return handle;
    }
    else
    {
        return FILE_NOT_OPENED_ERROR;
    }
}
TComponentResult CloseFile(TFileHandle handle)
{
    if (file_map.find(handle)!= file_map.end())
    {
        fclose(file_map[handle]);
        file_map[handle] = nullptr;
        file_map.erase(handle);
        return TComponentResult::SUCCESS;
    }
    else
    {
        return FILE_NOT_OPEN_ERROR;
    }
}

/// Function type representing file print formatted method
TComponentResult PrintFile(TFileHandle handle, const TString message)
{
    if (file_map.find(handle)!= file_map.end())
    {
        fprintf(file_map[handle],"%s",message);
        return TComponentResult::SUCCESS;
    }
    else
    {
        return FILE_NOT_OPEN_ERROR;
    }
}

/// Function type representing file write method
TComponentResult WriteFile(TFileHandle handle, const TChar *buffer, const TSize size)
{
    if (file_map.find(handle)!= file_map.end())
    {
        size_t bytes_written = fwrite(buffer,1,size,file_map[handle]);
        if (bytes_written == size)
        {
            return TComponentResult::SUCCESS;
        }
        else
        {
            return FILE_WRITE_ERROR;
        }
    }
    else
    {
        return FILE_NOT_OPEN_ERROR;
    }
}

#define COMPONENT_ID 8

int main(int argc, char** argv)
{
    std::string name         = "USISIM";
    std::string abbreviation = "SI"; 
    char filename[8192];
    int component_id = COMPONENT_ID;
    if (argc>=2)
    {
        name = std::string(argv[1]);
    }
    if (argc>=3)
    {
        abbreviation = std::string(argv[2]);
    }
    if (argc>=4)
    {
        component_id = atoi(argv[3]);
    }
    printf("Register telemetry of %s with ID=%d...\n",name.c_str(), component_id);

    CUSISim *comp = new CUSISim(component_id,name.c_str(),abbreviation.c_str());

    comp->RegisterGetEnv(getenv);
    comp->RegisterLogger(TestLog);
    comp->RegisterOpenFile(OpenFile);
    comp->RegisterCloseFile(CloseFile);
    comp->RegisterPrintFile(PrintFile);
    comp->RegisterWriteFile(WriteFile);
    comp->SetLogLevel(INFOLVL);
    comp->CBaseComponent::DefineTelemetry();
    comp->DefineTelemetry();    
    snprintf(filename,8192,"tm_usisim_%d.txt",component_id);
    comp->SaveTelemetryDescription(filename);
    snprintf(filename,8192,"tm_usisim_%d.cpp",component_id);
    comp->SaveTelemetrySourceCode(filename);
    snprintf(filename,8192,"tm_usisim_%d.py",component_id);
    comp->SaveTelemetryAsPython(filename);
    printf("Register telecommands of %s with ID=%d...\n",name.c_str(), component_id);
    comp->CBaseComponent::DefineCommands();    
    comp->DefineCommands();    
    snprintf(filename,8192,"tc_usisim_%d.txt",component_id);
    comp->SaveTeleCommands(filename);
    snprintf(filename,8192,"tc_usisim_%d.py",component_id);
    comp->SaveTeleCommandsAsPython(filename);
    snprintf(filename,8192,"tc_usisim_%d.js",component_id);
    comp->SaveTeleCommandsAsJavascript(filename);
    snprintf(filename,8192,"tc_usisim_%d.tdb",component_id);
    comp->SaveTeleCommandsAsDatabase(filename);
    printf("...finished\n");
    
    delete comp;

    return 0;
}

#endif // _TM
