///////////////////////////////////////////////////////////////////////////////
// Aurora Imaging Library
// Filename:    DmrShowFontFile.cpp
//
// Description: This program helps the user to display the characters
//              of a Dot Matrix Reader (SureDotOCR®) font file.
//
// © 1992-2026 Zebra Technologies Corp. and/or its affiliates
// All Rights Reserved
///////////////////////////////////////////////////////////////////////////////

#include "AIL.h"
#include "../../DmrUtil/C++/VisualizeFont.h"

//****************************************************************************
// Example description.
//****************************************************************************
void PrintHeader()
   {
   MosPrintf(AIL_TEXT("[EXAMPLE NAME]\n")
             AIL_TEXT("DmrShowFontFile\n\n")
             AIL_TEXT("[SYNOPSIS]\n")
             AIL_TEXT("This program displays the characters of a\n")
             AIL_TEXT("Dot Matrix Reader (SureDotOCR) font file (.mdmrf).\n\n"));

   MosPrintf(AIL_TEXT("Note that predefined font files can be found in\n")
             AIL_TEXT("your \\Aurora Imaging Library\\##\\Contexts installation directory.\n\n"));
   }

int MosMain()
   {
   PrintHeader();

   AIL_ID   AilApplication,    // Application identifier.
            AilSystem;         // System identifier.     

   // Allocate the application.
   MappAlloc(M_NULL, M_DEFAULT, &AilApplication);

   // Alloc the system
   MsysAlloc(M_DEFAULT, M_SYSTEM_HOST, M_DEFAULT, M_DEFAULT, &AilSystem);

   // Allocate a dmr context to stream the font.
   AIL_ID AilDmrContext = MdmrAlloc(AilSystem, M_DOT_MATRIX, M_DEFAULT, M_NULL);

   // Ask User to press any key to create a font file or to press 'e' to exit.
   AIL_TEXT_CHAR MyChar = ' ';

   while(MyChar != 'e' || MyChar != 'E')
      {
      MosPrintf(AIL_TEXT("Press 'E' to exit, or press any other key to load a font file.\n\n"));

      // Get the last character.
      MyChar = (AIL_TEXT_CHAR)MosGetch();

      if ( (MyChar == 'e') || (MyChar == 'E') )
         break;

      // Import a font interactively.
      MappControl(M_ERROR, M_PRINT_DISABLE);
      MdmrImportFont(M_INTERACTIVE, M_DMR_FONT_FILE, AilDmrContext, M_NEW_LABEL,
                     M_IMPORT_ALL_CHARS, M_DEFAULT);
      MappControl(M_ERROR, M_PRINT_ENABLE);

      if (MdmrInquire(AilDmrContext, M_NUMBER_OF_FONTS, M_NULL) == 0)
         {
         MosPrintf(AIL_TEXT("File opening failed.\n"));
         MosPrintf(AIL_TEXT("Please check the context and make sure you have a Full license.\n\n"));
         continue;
         }

      // Display all the character font in a single display.
      CVisualizeFont DisplayFont(AilSystem, AilDmrContext);

      DisplayFont.VisualizeFont();
      DisplayFont.SaveDisplayFontImage();

      // Remove the font.
      MdmrControl(AilDmrContext, M_FONT_DELETE, M_FONT_INDEX(0));
      }

   // Free the dmr context.
   MdmrFree(AilDmrContext);

   // Free system and application.
   MsysFree(AilSystem);
   MappFree(AilApplication);

   return 0;
   }

