/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/
/*******************************************************************************
* Copyright (C) 2020 Microchip Technology Inc. and its subsidiaries.
*
* Subject to your compliance with these terms, you may use Microchip software
* and any derivatives exclusively with Microchip products. It is your
* responsibility to comply with third party license terms applicable to your
* use of third party software (including open source software) that may
* accompany Microchip software.
*
* THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
* EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
* WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
* PARTICULAR PURPOSE.
*
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
* INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
* WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
* BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
* FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
* ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
* THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************
#include <string.h>

#include "app.h"
#include "definitions.h"                // SYS function prototypes
#include "DirectC/dpuser.h"
#include "DirectC/dputil.h"
#include "DirectC/dpalg.h"
#include "DirectC/G3Algo/dpG3alg.h"
#include "DirectC/dpcom.h"
#include <stddef.h>



// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************


#define APP_DATA_LEN                   (512)
#define APP_LED_READ_TOGGLE_ITER       (50)

#ifdef ENABLE_G3_SUPPORT
         #define APP_SELECTED_DEVICE_FAMILLY (1u)

// #if(defined(ENABLE_G5_SUPPORT) && defined(ENABLE_RTG4_SUPPORT)) //IGLOO support 
//     #error "Current example only handle one device family selected"
// #else
//     #ifdef ENABLE_G5_SUPPORT
//         #define APP_SELECTED_DEVICE_FAMILLY (G5_FAMILY)
//     #else
//         #ifdef ENABLE_RTG4_SUPPORT
//             #define APP_SELECTED_DEVICE_FAMILLY (RTG4_FAMILY)
//         #else
//             #error "Device Family case not supported in this example"
//         #endif
//     #endif
 #endif
// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APP_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/
APP_DATA appData;

void APP_Init(void)
{
    /* Place the App state machine in its initial state. */
    appData.state = APP_STATE_INIT;
    dp_jtag_init();
//   printf("%s\n", &dat[0]);
}

void APP_Tasks(void)
{

    /* Check the application's current state. */
    switch ( appData.state )
    {
        /* Application's initial state. */
        case APP_STATE_INIT:
        {
            bool appInitialized = true;

            if (appInitialized)
            {
#ifdef ENABLE_DISPLAY
          dp_display_text("\rState: APP_STATE_INIT\r\n" );
#endif
                appData.state = APP_DIRECTC_INIT;
            }

            break;
        }

        case APP_DIRECTC_INIT:
        {
#ifdef ENABLE_DISPLAY
          dp_display_text("\rState: APP_DIRECTC_INIT\r\n" );
#endif
            error_code = DPE_SUCCESS;
            
            dp_check_and_get_image_size();
            if (error_code != DPE_SUCCESS)
            {
                appData.state = APP_ERROR;
            }
            else
            {
#ifdef ENABLE_DISPLAY
                dp_display_text("\r\nSuccessfully read .DAT file");
#endif
                device_family = APP_SELECTED_DEVICE_FAMILLY;
                appData.directcState = APP_DIRECTC_STATE_INIT;
                appData.state = APP_DIRECTC_SET_CMD;
                dp_check_image_crc();
            }

        }
            break;

        case APP_DIRECTC_SET_CMD:
        {
#ifdef ENABLE_DISPLAY
            dp_display_text("\rState: APP_DIRECTC_SET_CMD");
            dp_display_text("\r\nDirectC State Read = ");
            dp_display_value(appData.directcState,DEC);
#endif
            if (appData.directcState == APP_DIRECTC_STATE_INIT)
            {
                Action_code = DP_VERIFY_ACTION_CODE;
                appData.directcState = APP_DIRECTC_STATE_READ_ID;
                appData.state = APP_DIRECTC_TOP;
#ifdef ENABLE_DISPLAY
            dp_display_text("\r\nDirectC State Device Info");
#endif
            break;
            }
            
            if (appData.directcState == APP_DIRECTC_STATE_PROGRAM_ID)
            {
                Action_code = DP_PROGRAM_ACTION_CODE;
                appData.directcState = APP_DIRECTC_STATE_READ_ID;
                appData.state = APP_DIRECTC_TOP;
#ifdef ENABLE_DISPLAY
            dp_display_text("\r\nDirectC State Program");
#endif
            break;
            }        
            
            if (appData.directcState == APP_DIRECTC_STATE_READ_ID)
            {
                Action_code = DP_READ_IDCODE_ACTION_CODE;
                appData.directcState = APP_DIRECTC_STATE_VERIFY;
                appData.state = APP_RESETstate;
#ifdef ENABLE_DISPLAY
            dp_display_text("\r\nDirectC State Read ID");
#endif
            break;
            }
            
            if (appData.directcState == APP_DIRECTC_STATE_VERIFY)
            {
                Action_code = DP_VERIFY_ACTION_CODE;
                appData.directcState = APP_RESET; 
                appData.state = APP_RESETstate;
#ifdef ENABLE_DISPLAY
            dp_display_text("\r\nDirectC State Verify");
#endif
            break;
            }
            

            else
            {
                //appData.state = //mention state APP_WAIT_PUSH_BUTTON; error
            }
        }
            break;   
            
        case APP_DIRECTC_TOP:
        {
#ifdef ENABLE_DISPLAY
            dp_display_text("\r\nState: APP_DIRECTC_TOP" );
            dp_display_text("\r\nAction_code = ");
            dp_display_value(Action_code,DEC);
#endif
            dp_top();

//            dp_perform_action();
#ifdef ENABLE_DISPLAY
            dp_display_text("\r\nExit code = ");
            dp_display_value(error_code,DEC);
#endif

            if (error_code == DPE_SUCCESS)
            {
                appData.state = APP_DIRECTC_SET_CMD;
            }
            
            if(appData.directcState == APP_RESET)
            {
                appData.state = APP_RESETstate;
            }
            else
            {
                appData.state = APP_ERROR;
            }
        }
            break;

        case APP_ERROR:
            /* The application comes here when the demo has failed. */
#ifdef ENABLE_DISPLAY
            dp_display_text("APP_ERROR\r\n");
#endif

            /* Wait until external reset */
            while(1);
            break;
            
        case APP_RESETstate:
            /* The application comes here when the demo has failed. */
#ifdef ENABLE_DISPLAY
            dp_display_text("APP_RESET\r\n");
#endif

            /* Wait until external reset */
            while(1);
            break;

        /* The default state should never be executed. */
        default:
        {
            /* TODO: Handle error in application's state machine. */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */
