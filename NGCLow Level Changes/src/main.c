/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes
#include "app.h"
// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************




int main ( void )


{
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    APP_Init();
    GPIO_PB01_Clear();
    GPIO_PB00_Clear();
    GPIO_PB02_Clear();
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        //GPIO_PB02_Toggle(); 
        //GPIO_PB04_Toggle();
        //GPIO_PC30_Toggle();
        //GPIO_PC31_Toggle();
        //GPIO_PA27_Toggle();
        //       GPIO_PB01_Toggle(); 
        //GPIO_PA27_Toggle();
        //((port_group_registers_t*)0)->PORT_OUTTGL = ((uint32_t)1U << 27U);
        //PORT_REGS->GROUP[0].PORT_OUTTGL = 0x8000000;
        //       GPIO_PB05_Toggle(); 
        //       GPIO_PD08_Toggle();

      APP_Tasks();
        
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

