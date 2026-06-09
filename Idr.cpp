//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "SyncObjs.hpp"
#include "Main.h"

USEFORM("Main.cpp", FMain_11011981);
USEFORM("TypeInfo.cpp", FTypeInfo_11011981);
USEFORM("StringInfo.cpp", FStringInfo_11011981);
USEFORM("Explorer.cpp", FExplorer_11011981);
USEFORM("InputDlg.cpp", FInputDlg_11011981);
USEFORM("FindDlg.cpp", FindDlg_11011981);
USEFORM("EditFunctionDlg.cpp", FEditFunctionDlg_11011981);
USEFORM("AboutDlg.cpp", FAboutDlg_11011981);
USEFORM("EditFieldsDlg.cpp", FEditFieldsDlg_11011981);
USEFORM("KBViewer.cpp", FKBViewer_11011981);
USEFORM("UfrmFormTree.cpp", IdrDfmFormTree_11011981);
USEFORM("Legend.cpp", FLegend_11011981);
USEFORM("Hex2Double.cpp", FHex2DoubleDlg_11011981);
USEFORM("Plugins.cpp", FPlugins);
USEFORM("ActiveProcesses.cpp", FActiveProcesses);
USEFORM("IdcSplitSize.cpp", FIdcSplitSize);
USEFORM("ProgressBar.cpp", FProgressBar);
//---------------------------------------------------------------------------
//CLI globals (defined in Main.cpp)
extern bool     CLI_MODE;
extern String   CLIExeFile;
extern String   CLIOutputDir;
extern int      CLIVersion;
extern int      CLIDumpFlags;

static bool HasCLIArg(const char* arg)
{
    for (int i = 1; i <= ParamCount(); i++)
    {
        if (SameText(ParamStr(i), arg)) return true;
    }
    return false;
}

static String GetCLIArgValue(const char* arg, String defaultVal)
{
    for (int i = 1; i <= ParamCount(); i++)
    {
        if (SameText(ParamStr(i), arg) && i < ParamCount())
            return ParamStr(i + 1);
    }
    return defaultVal;
}
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    try
    {
         //Check for --cli flag
         CLI_MODE = HasCLIArg("--cli");

         if (CLI_MODE)
         {
             //Parse CLI arguments
             CLIExeFile = ParamStr(2);  //First arg after --cli
             if (CLIExeFile.IsEmpty() || CLIExeFile[1] == '-')
             {
                 printf("Usage: Idr.exe --cli <exe_file> [options]\n");
                 printf("  --version N       Delphi version (4-2014, 0=auto)\n");
                 printf("  --output-dir DIR  Output directory\n");
                 printf("  --dump-asm        Export disassembly\n");
                 printf("  --dump-map        Export MAP file\n");
                 printf("  --dump-idc        Export IDC script\n");
                 printf("  --dump-classes    Export class hierarchy\n");
                 printf("  --dump-strings    Export string references\n");
                 printf("  --dump-proto      Export procedure prototypes\n");
                 return 1;
             }

             CLIVersion = StrToIntDef(GetCLIArgValue("--version", "0"), 0);
             CLIOutputDir = GetCLIArgValue("--output-dir", "");
             CLIDumpFlags = 0;

             if (HasCLIArg("--dump-asm"))     CLIDumpFlags |= CLI_DUMP_ASM;
             if (HasCLIArg("--dump-map"))     CLIDumpFlags |= CLI_DUMP_MAP;
             if (HasCLIArg("--dump-idc"))     CLIDumpFlags |= CLI_DUMP_IDC;
             if (HasCLIArg("--dump-classes"))  CLIDumpFlags |= CLI_DUMP_CLASSES;
             if (HasCLIArg("--dump-strings"))  CLIDumpFlags |= CLI_DUMP_STRINGS;
             if (HasCLIArg("--dump-proto"))    CLIDumpFlags |= CLI_DUMP_PROTO;

             //Default: export map if nothing specified
             if (!CLIDumpFlags) CLIDumpFlags = CLI_DUMP_MAP;
         }

         Randomize();
         Application->Initialize();
         Application->HelpFile = "";
		 Application->CreateForm(__classid(TFMain_11011981), &FMain_11011981);
         Application->CreateForm(__classid(TFExplorer_11011981), &FExplorer_11011981);
         Application->CreateForm(__classid(TFTypeInfo_11011981), &FTypeInfo_11011981);
         Application->CreateForm(__classid(TFStringInfo_11011981), &FStringInfo_11011981);
         Application->CreateForm(__classid(TFInputDlg_11011981), &FInputDlg_11011981);
         Application->CreateForm(__classid(TFindDlg_11011981), &FindDlg_11011981);
         Application->CreateForm(__classid(TFEditFunctionDlg_11011981), &FEditFunctionDlg_11011981);
         Application->CreateForm(__classid(TFEditFieldsDlg_11011981), &FEditFieldsDlg_11011981);
         Application->CreateForm(__classid(TFAboutDlg_11011981), &FAboutDlg_11011981);
         Application->CreateForm(__classid(TFKBViewer_11011981), &FKBViewer_11011981);
         Application->CreateForm(__classid(TFLegend_11011981), &FLegend_11011981);
         Application->CreateForm(__classid(TFHex2DoubleDlg_11011981), &FHex2DoubleDlg_11011981);
         Application->CreateForm(__classid(TFPlugins), &FPlugins);
         Application->CreateForm(__classid(TFActiveProcesses), &FActiveProcesses);
         Application->CreateForm(__classid(TFIdcSplitSize), &FIdcSplitSize);
         Application->CreateForm(__classid(TFProgressBar), &FProgressBar);

         if (CLI_MODE)
         {
             FMain_11011981->RunCLI();
         }
         else
         {
             Application->Run();
         }
    }
    catch (Exception &exception)
    {
         Application->ShowException(&exception);
    }
    return 0;
}
//---------------------------------------------------------------------------
