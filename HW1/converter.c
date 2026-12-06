#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
/* Per case, take column (3) (tz in Gyr) of .magnitude_F### file as input. Then take columns (1) (log-age-year) and (9) (M_galaxy) from .4color file. Call these tz, lay, and Mg respectively. Convert lay into Gyr so it can be compared with tz: call this convlay. For every tz, find the nearest value of convlay and then grab the corresponding Mg. Perform the calculation on Mg: float add = -2.5*log(10^(11)/Mg). Then, later, go through the magnitude file and add this number to the magnitude value. */

	FILE *infile1;//1b.magnitude_F120
	FILE *infile2;//1b.4color
	FILE *outfile;//adjusted_F120_1b.dat
	char *mode1 = "rt";
	char *mode2 = "wt";
	infile1 = fopen("1b.magnitude_F120",mode1);
	infile2 = fopen("1b.4color",mode1);
	outfile = fopen("adjusted_F120_1b.dat",mode2);
	if (infile1 ==NULL)
		{
			fprintf(stderr,"Can't open 1b.magnitude_F120\n");
			exit (1);
		}
	if (infile2 ==NULL)
		{
			fprintf(stderr,"Can't open 1b.4color\n");
			exit (1);
		}
	int i,j;
	float gendate;
	float waste;//to be re-written many times, to cycle through the columns
	float genflux;
	float readdate;//date read from infile
	float readflux;//flux read from infile
	float currentreaddate;
	float currentreadflux;
	char line1[17];
	char line2[17];
	char tz[10];
	char *tmp;
	j=0;
	int num1,num2;
	num1=0;
	num2=0;
	int permanum;
	float difference;//between gendate and readdate
	while((fgets(line1,17,infile1)!=NULL)&&(num1<30))
	{
		if(num1%15==3)
		{
			sscanf (line1, "%f", &tz[1]);//3
			printf ("tz = %f\t", tz[1]);
			printf ("num1= %d\n",num1);
			//fgets(line1,17,infile2);
			//printf ("genflux = %.10lf\n", genflux);
			/*if(num2>=27)
			{
				while((fgets(line2, 17, infile2) != NULL))
				{
					sscanf (line2, "%lf", &readdate);
					difference=(gendate-readdate);
					fgets(line2, 17, infile1);//reads flux
					sscanf (line2, "%lf", &readflux);
					//printf("readflux=%lf\n",readflux);
					if(fabs(difference)<=0.02)
					{
			 	//fprintf(outfile,"gendate=%.10lf\tgenflux=%.10lf\treaddate = %.10lf\treadflux=%.10lf\n",gendate,genflux,readdate,readflux);
					}
					fgets(line2, 17, infile2);//for the error (3rd column)
					if(fabs(difference)<=0.02)
					{break;}		
				}
				rewind(infile1);//starts at top of infile1
			}*/
		}
	num1++;
	}
   	fclose(infile1);  /* close the file prior to exiting the routine */
	fclose(infile2);
	fclose(outfile);
	return (0);
}
