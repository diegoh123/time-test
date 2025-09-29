/*
 * Copyright (c) <2017 - 2030>, ETH Zurich and Bilkent University
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 * - Redistributions in binary form must reproduce the above copyright notice, this
 *   list of conditions and the following disclaimer in the documentation and/or other
 *   materials provided with the distribution.
 * - Neither the names of the ETH Zurich, Bilkent University,
 *   nor the names of its contributors may be
 *   used to endorse or promote products derived from this software without specific
 *   prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

  Authors: 
  Mohammed Alser
	  mohammed.alser AT inf DOT ethz DOT ch
  Date:
  September 22nd, 2019
*/


/* Include Files */
#include "SneakySnake.h"
#include "stdio.h" 
#include <time.h>


/* Function Definitions */

/*
 * Arguments    : int ReadLength
 *                const char RefSeq[ReadLength]
 *                const char ReadSeq[ReadLength]
 *                int EditThreshold
 *                int KmerSize (t)
 *                int DebugMode
 *				  int IterationNo (y)
 * Return Type  : int Accepted
 */
int SneakySnake(int ReadLength, char * RefSeq, char * ReadSeq, int EditThreshold, int KmerSize, int DebugMode, int IterationNo)
{
	int Accepted=1;
	int n;
	int e;
	int K;
	int index=0;
	int Edits=0;
	int count = 0;
	int GlobalCount=0;
	
	int KmerStart=0;
	int KmerEnd=0;
	
	int roundsNo=0;

	//timing stuff
	clock_t main_diagS, main_diagE;
	clock_t upper_diagS, upper_diagE;
	clock_t lower_diagS, lower_diagE;
	clock_t per_chipS, per_chipE;
	clock_t up_mazeS, up_mazeE;
	clock_t all_kS, all_kE;

	double total_main = 0, ave_main = 0, main_call = 0;
	double total_upper = 0, ave_upper = 0, upper_call = 0;
	double total_lower = 0, ave_lower = 0, lower_call = 0;
	double total_per = 0, ave_per = 0, per_call = 0;
	double total_maze = 0, ave_maze = 0, maze_call = 0;
	double total_all = 0, ave_all = 0, all_call = 0;

	if (DebugMode){
		printf("%2d - ", 0);
		for (n = 0; n < (ReadLength) ; n++) {
			if (n%10==0)
				printf("_%2d       ",n);
		}
		printf("\n");
		// Main Diagonal
		////////////////////////////////////////////
		printf("%2d - ", 0);
		for (n = 0; n < (ReadLength) ; n++) {
			if (ReadSeq[n]!= RefSeq[n]) {
				printf("1");
			}
			else if (ReadSeq[n]== RefSeq[n]) {
				printf("0");
			}
		}
		printf("\n");
		////////////////////////////////////////////
		//  Upper & Lower Diagonals
		////////////////////////////////////////////
		for (e = 1; e <= EditThreshold; e++) {
			count=0;
			///////////////////////////////////////////////////
			//  Shift Read to Right-hand side (Upper Diagonals: Deletion)
			printf("%2d - ",e);
			for (n = 0; n < (ReadLength) ; n++) {
				if (n<e) 
					printf("1");
				else if (ReadSeq[n-e]!= RefSeq[n])
					printf("1");
				else if (ReadSeq[n-e]== RefSeq[n]) {
					printf("0");
				}
			}
			printf("\n");
			///////////////////////////////////////////////////
			//  Shift Read to Left-hand side (Lower Diagonals: Insertion)
			printf("%2d - ",e+EditThreshold);
			for (n =0; n < (ReadLength) ; n++) {
				if (n>ReadLength-e-1) 
					printf("1");
				else if (ReadSeq[n+e]!= RefSeq[n])
					printf("1");
				else if (ReadSeq[n+e]== RefSeq[n]) {
					printf("0");
				}					
			}
			printf("\n");
			
		}
	}
	else{

		all_kS = clock();
		// Go through each Kmer
		for(K=0; K < (ReadLength/KmerSize); K++){
			KmerStart= K*KmerSize;
			if (K < (ReadLength/KmerSize)-1)
				KmerEnd = (K+1)*KmerSize;
			else
				KmerEnd = ReadLength;
			
			index=(KmerStart);
			roundsNo=1;
			
			//per chip
			per_chipS = clock();
			while (index<KmerEnd) {
				GlobalCount=0;
				
				main_diagS = clock();
				// Main Diagonal
				////////////////////////////////////////////
				for (n = (index); n < (KmerEnd) ; n++) {
					if (ReadSeq[n]!= RefSeq[n]) {
						goto EXIT1;
					}
					else if (ReadSeq[n]== RefSeq[n]) {
						GlobalCount=GlobalCount+1;
					}
				}

				EXIT1:
				main_diagE = clock();
				total_main += 1000.0 * (main_diagE - main_diagS) / CLOCKS_PER_SEC;
				main_call++;
				
				if (GlobalCount ==(KmerEnd-KmerStart))
					goto LOOP;
				
				////////////////////////////////////////////
				//  Upper & Lower Diagonals
				////////////////////////////////////////////
				for (e = 1; e <= EditThreshold; e++) {
					count=0;
					///////////////////////////////////////////////////
					//  Shift Read to Right-hand side (Upper Diagonals: Deletion)
					upper_diagS = clock();
					for (n = (index); n < (KmerEnd) ; n++) {
						if (n<e) 
							goto EXIT2; // fill the shifted chars with Ones
						else if (ReadSeq[n-e]!= RefSeq[n])
							goto EXIT2;
						else if (ReadSeq[n-e]== RefSeq[n]) {
							count=count+1;
						}
					}
					EXIT2:
					upper_diagE = clock();
					total_upper += 1000.0 * (upper_diagE - upper_diagS) / CLOCKS_PER_SEC;
					upper_call++;
				
					if (count>GlobalCount) {
						GlobalCount = count;
					}
					if (count ==(KmerEnd-KmerStart))
						goto LOOP;
					
					count=0;
					///////////////////////////////////////////////////
					//  Shift Read to Left-hand side (Lower Diagonals: Insertion)
					lower_diagS = clock();
					for (n = (index); n < (KmerEnd) ; n++) {
						if (n>ReadLength-e-1) 
							goto EXIT3;
						else if (ReadSeq[n+e]!= RefSeq[n])
							goto EXIT3;
						else if (ReadSeq[n+e]== RefSeq[n]) {
							count=count+1;
						}					
					}
					EXIT3:
					lower_diagE = clock();
					total_lower += 1000.0 * (lower_diagE - lower_diagS) / CLOCKS_PER_SEC;
					lower_call++;
				
					if (count>GlobalCount) {
						GlobalCount = count;
					}
					if (count ==(KmerEnd-KmerStart))
						goto LOOP;
				}
				
				//update the maze/checkpoint
				//if (DebugMode==1) 
					//printf("GlobalCount: %d, index: %d \n", GlobalCount,index);
				up_mazeS = clock();
				index = index+GlobalCount; // we add one here to skip the error that causes the segmentation
				if (index<(KmerEnd)) {
					Edits=Edits+1;
					index=index+1;
				}
				if (roundsNo>IterationNo)
					goto LOOP;
				roundsNo=roundsNo+1;
				if (Edits > EditThreshold)
					return 0;
				up_mazeE = clock();
				total_maze += 1000.0 * (up_mazeE - up_mazeS) / CLOCKS_PER_SEC;
				maze_call++;
				
				////////////////////////////////////////////
				// END of Building the Hamming masks
				/////////////////////////////////////////////////
				/////////////////////////////////////////////////
				//// if not sure about the number of matches, try finding the best PATH within a Kmer		
			}
			per_chipE = clock();
			total_per += 1000.0 * (per_chipE - per_chipS) / CLOCKS_PER_SEC;
			per_call++;		
				
			////////////////////////////////////////////////
			////////////////////////////////////////////////
			LOOP:
			/* Backtracking Step
			PrvSource    Source      # Edits
			2----------> 2-1-0-3-4   0-1-2-3-4 
			1----------> 2-1-0-3-4   1-0-1-2-3 
			0----------> 2-1-0-3-4   2-1-0-1-2   
			3----------> 2-1-0-3-4   3-2-1-0-1 
			4----------> 2-1-0-3-4   4-3-2-1-0 
			
			if (PreviousSource==0) {
				if (Source>EditThreshold) 
					Edits=abs(Source-EditThreshold);
				else 
					Edits=Source;
			}
			else if (PreviousSource<=EditThreshold && Source<=EditThreshold)
				Edits=abs(Source-PreviousSource);
			else if (PreviousSource<=EditThreshold && Source>EditThreshold)
				Edits= PreviousSource+ abs(Source-EditThreshold);
			else if (PreviousSource>EditThreshold && Source<=EditThreshold)
				Edits= Source + abs(PreviousSource-EditThreshold);
			else if (PreviousSource>EditThreshold && Source>EditThreshold)
				Edits=abs(Source-PreviousSource);
			GlobalCount=(Edits>(KmerSize-GlobalCount))?(KmerSize-abs(Edits-(KmerSize-GlobalCount))):GlobalCount;
			*/
			/////////////////////////////////////////////////
			
			//GlobalCount=GlobalCount +Edits;
			/*if (DebugMode==1) {
				printf("Global Count: %d, Edits: %d\n",GlobalCount,Edits);
			}*/

			if (Edits > EditThreshold)
				return 0;	
		}		
		
		all_kE = clock();
		total_all += 1000.0 * (all_kE - all_kS) / CLOCKS_PER_SEC;
		all_call++;

		//TIMING STUFF
		ave_main = total_main/main_call;
		ave_upper = total_upper/upper_call;
		ave_lower = total_lower/lower_call;
		ave_maze = total_maze/maze_call;
		ave_per = total_per/per_call;
		ave_all = total_all/all_call;

		printf("Ave Main diagonal took %.3f ms\n", ave_main);
		printf("Ave Upper diagonal took %.3f ms\n", ave_upper);
		printf("Ave Lower diagonal took %.3f ms\n", ave_lower);
		printf("Ave Update checkpoint/maze decision took %.3f ms\n", ave_maze);
		printf("Ave per chip (one kmer) took %.3f ms\n", ave_per);	
		printf("Ave All kmers took %.3f ms\n", ave_all);
	}	
	////////////////////////////////////////////////
	////////////////////////////////////////////////
	////////////////////////////////////////////////
	////////////////////////////////////////////////
	////////////////////////////////////////////////

	return Accepted;
}
