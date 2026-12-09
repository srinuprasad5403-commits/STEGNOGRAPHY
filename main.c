#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "common.h"
int main(int argc, char *argv[])
{
    EncodeInfo encodeInfo;
    DecodeInfo decodeInfo;

    if( argc == 1 )
    {
	// print -> Error + usage msg
    printf("Error: Number of arguements should be greater than 4 and less than 5");
	return failure;
    }

    int opr = check_operation(argv[1]);

    if( opr == encode )
    {
	if( argc < 4 || argc > 5 )
	{
	    // print -> Error + usage msg
        printf("Error : The Number of arguements should be greater than 4 and less than 5");
	    return failure;
	}
    else {
      
       if( do_encoding(argv, &encodeInfo)==failure){
        printf("Error : Encoding Failed");
        return failure;

    }

       }
       return success;
    }


    
    else if( opr == decode )
    {
	if( argc < 3 || argc > 4 )	
	{
	    // print -> Error + usage msg
         printf("Error : The Number of arguements should be greater than 3 and less than 4");
	    return failure;
	    
	}
    
    else
    {
     if(do_decoding(argv, &decodeInfo)==failure){
        printf("Error : Decoding Failed");
        return failure;

       }

       }
       return success;
    }
	// Print -> Error + usage msg
  //  printf("Error: The Operation type is Unsupported please enter valid operation");
    
   // return failure;
   // return success;
}
    
   // return success;