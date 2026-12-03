/*
Name of the Author : HARI HARA GANESH A
Project Name : Stegnography
Project number: 2
Date of Submission : 31/10/2026
*/
#include <stdio.h>
#include "encode.h"
#include "decode.h"
int main(int argc, char *argv[])
{ 
    EncodeInfo encodeInfo; //declaring the decode and encode structure name 
    DecodeInfo decodeInfo;

    if( argc == 1 )
    {
	// print -> Error + usage msg
    printf("Error -> The command line argument unsupported with one argument\n");
	return 0;
    }

    int opr = check_operation(argv[1]); // check the operation type

    if( opr == encode )
    {
	if( argc < 4 || argc > 5 ) // The argument count for encoding should be 4 or 5
	{
	    // print -> Error + usage msg
        printf("Error -> The Encoding argments are underbounded or overbounded\n");
	    return 0;
	}
    if (do_encoding(argv, &encodeInfo) == success)
    {
        printf("------------THE SECRET MESSAGE ENCODED----------------\n");
    }
    else
    {
        printf("---------------------\n");
        printf("   Encoding failed    \n");
        printf("---------------------\n");
        

    }

    }
    else if( opr == decode )
    {
	if( argc < 3 || argc > 4 )	// The argument count for decoding should be 3 or 4
	{
	    // print -> Error + usage msg
    printf("Error -> The Decoding argments are underbounded or overbounded\n");
    return 0;
	}
    else
    {
        if(do_decoding(argv, &decodeInfo) == success)
         printf("------------DECODED THE SCECRET MESSAGE----------------\n");
        else
        {
        printf("---------------------\n");
        printf("   Decoding failed    \n");
        printf("---------------------\n");
        }

    }
    }
    else
    {
	// Print -> Error + usage msg
    printf("Error -> Pass the valid number of command line arguments \n");
    printf("TRY AGAIN\n");
    }
    return 0;
}

