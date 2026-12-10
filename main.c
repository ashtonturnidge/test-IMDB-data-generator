#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "movies.h"
#define MAXSIZE 100

int main(int argc, char* argv[])
{
    srand(time(NULL));
    if(argc < 5) return 1;
    else {
        int vO, vT, vTh;
        int desiredEntires;
        sscanf(argv[1], "%d", &vO);
        sscanf(argv[2], "%d", &vT);
        sscanf(argv[3], "%d", &vTh); // Num Movies
        sscanf(argv[4], "%d", &desiredEntires);
        
        int numNames = vO > vT ? vT : vO; 
        size_t maxSize = (numNames * sizeof(char *) * MAXSIZE);
        char **firstNames = malloc(maxSize);
        char **lastNames = malloc(maxSize);
        char **movies = malloc(vTh * sizeof(char*));
        if(firstNames == NULL || lastNames == NULL || movies == NULL) return 1;
        
        FILE* fptrfn;
        FILE* fptrln;
        fptrfn = fopen("firstnames", "r");
        fptrln = fopen("lastnames", "r");
        if(fptrfn == NULL) return 1;
        if(fptrln == NULL) return 1;
        for(int i = 0; i < numNames; ++i) {
            firstNames[i] = malloc(MAXSIZE * sizeof(char));
            lastNames[i] = malloc(MAXSIZE * sizeof(char));
            if(fgets(firstNames[i], maxSize, fptrfn)!= NULL);
            if(fgets(lastNames[i], maxSize, fptrln) != NULL);
            firstNames[i][strcspn(firstNames[i], "\n")] = '\0';
            lastNames[i][strcspn(lastNames[i], "\n")] = '\0';
        }
        fclose(fptrfn);
        fclose(fptrln);
        
        char **primaryName = malloc(numNames * sizeof(char*) + 100);
    
        // fill primaryName array
        for(int i = 0; i < (numNames); ++i) {
            int fnI = rand() % (numNames);
            char *fn = firstNames[fnI];
            int lnI = rand() % (numNames);
            char *ln = lastNames[lnI];
            size_t length = strlen(fn) + strlen(ln) + 8;
            primaryName[i] = malloc(length);
            snprintf(primaryName[i], length, "%s %s", fn, ln);
            
        }
        
        //create string array for movie titles
        for(int i = 0; i < vTh; ++i) {
            int rng = rand() % SIZEONE;
            int rng2 = rand() % SIZETWO;
            int rng3 = rand() % SIZETHREE;
            int rng4 = rand() % SIZEFOUR;
            const char *article = movieArticle[rng];
            const char *subject = movieSubjects[rng2];
            const char *adjective = movieAdjectives[rng3];
            const char *subjectTwo = movieSubjectTwo[rng4];
            size_t length = strlen(article) + strlen(subject) + strlen(adjective) + strlen(subjectTwo) + 24;
            movies[i] = malloc(length);
            snprintf(movies[i], length, "%s %s %s %s", article, subject, adjective, subjectTwo);
            
        
        }
        
        //write to file 
        FILE *fnameptr;
        FILE *fmovieptr;
        FILE *fratingsptr;
        FILE *fprincipalptr;
        
        fnameptr = fopen("test-names.tsv", "w");
        fprintf(fnameptr, "nconst	primaryName	birthYear	deathYear	primaryProfession	knownForTitles");
        for(int i = 0; i < numNames; ++i) {
            fprintf(fnameptr, "\n");
            size_t length = (6 * sizeof(char));
            char* nconst = malloc(length);
            if((i+1) > 99) {
                snprintf(nconst, length, "ta%d", (i+1));
            } else if ((i+1) > 9) {
                snprintf(nconst, length, "ta0%d", (i+1));
            } else snprintf(nconst, length, "ta00%d", (i+1));
            fprintf(fnameptr, nconst);
            fprintf(fnameptr, "\t");
            fprintf(fnameptr, primaryName[i]);
            
            fprintf(fnameptr, "\t");
            
            int birthYear = rand() % (2000 - 1970 + 1) + 1970;
            size_t lengtht = (24 * sizeof(char));
            char *buff = malloc(lengtht);
            snprintf(buff, (lengtht), "%d", birthYear);
            fprintf(fnameptr, buff);
            
            fprintf(fnameptr, "\t");
            
            int deathOffset = rand() % (80 - 40 + 1) + 40;
            if(deathOffset > 60) {
                snprintf(buff, (lengtht), "%s", "\\N");
            } else snprintf(buff, lengtht, "%d", (birthYear + deathOffset));
            fprintf(fnameptr, buff);
            
            fprintf(fnameptr, "\t");
            int g = rand() % (2);
            if(g == 0) {
                snprintf(buff, lengtht, "%s", "actor");
            } else snprintf(buff, lengtht, "%s", "actress");
            fprintf(fnameptr, buff);
            
            fprintf(fnameptr, "\t");
            
            g = rand() % (5 - 1 + 1) + 1; // random amount of movies acted in between 1 and 5
            for(int j = 0; j < g; ++j) {
                int m = rand() % (70 - 1 + 1) + 1;
                if(m > 9)
                snprintf(buff, lengtht, "tf0%d", m);
                else
                snprintf(buff, lengtht, "tf00%d", m);
                fprintf(fnameptr, buff);
                if(j < (g-1))
                    fprintf(fnameptr, ",");
            }
            
            
        }
        fclose(fnameptr);
        
        fmovieptr = fopen("test-titles.tsv", "w");
        fprintf(fmovieptr, "tconst	titleType	primaryTitle	originalTitle	isAdult	startYear	endYear	runtimeMinutes	genres\n");
        for(int i = 0; i < vTh; ++i) {
            size_t length = 240;
            char* buff = malloc(length * sizeof(char));
            if((i+1) > 99) 
                snprintf(buff, length, "tf%d", (i+1));
            else if ((i+1) > 9) 
                snprintf(buff, length, "tf0%d", (i+1));
            else snprintf(buff, length, "tf00%d", (i+1));
            fprintf(fmovieptr, buff);
            
            
            char *titletype = malloc(24 * sizeof(char));
            
            int rng = rand() % (MOVIETYPES + 1);
            
            snprintf(titletype, (24 * sizeof(char)), "%s", movieTypes[rng]);
            
            char *genre = malloc(24 * sizeof(char));
            
            rng = rand() % (GENRETYPES + 1);
            int rng2 = rand() % (GENRETYPES + 1);
            snprintf(genre, (24 * sizeof(char)), "%s,%s", genres[rng], genres[rng2]);
            
            int runtime = rand() % (120 - 40 + 1) + 40;
            int startYear = rand() % (2000 - 1970 + 1) + 1970;
            int offset = rand() % (40);
            snprintf(buff, length, "\t%s\t%s\t%s\tNo\t%d\t%d\t%d\t%s",
            titletype, movies[i], movies[i], startYear, (startYear + offset), runtime, genre);
            fprintf(fmovieptr, buff);
            if(i < vTh-1) fprintf(fmovieptr, "\n");
            
        }
        fclose(fmovieptr);
        
        //test ratings
        
        fratingsptr = fopen("test-ratings.tsv", "w");
        fprintf(fratingsptr, "tconst	averageRating	numVotes\n");
        for(int i = 0; i < vTh; ++i) {
            size_t length = 128;
            char *buff = malloc(length * sizeof(char));
            if((i+1) > 99) {
                snprintf(buff, length, "tf%d", (i+1));
            } else if ((i+1) > 9) { snprintf(buff, length, "tf0%d", (i+1)); }
            else snprintf(buff, length, "tf00%d", (i+1));
            fprintf(fratingsptr, buff);
            
            int rng = rand() % (20000);
            int rng2 = rand() % (10);
            int rng3 = rand() % (10);
            snprintf(buff, length, "\t%d.%d\t%d", rng2, rng3, rng);
            fprintf(fratingsptr, buff);
            if(i < vTh-1) fprintf(fratingsptr, "\n");
            
        }
        fclose(fratingsptr);
        
        fprincipalptr = fopen("test-principals.tsv", "w");
        fprintf(fprincipalptr, "tconst	ordering	nconst	category	job	characters\n");
        for(int i = 0; i < vTh-1; ++i) {
            int rng = rand() % (vTh-1) + 1;
            int rng2 = rand() % (numNames-1) + 1;
            int rng3 = rand() % (2);
            int rng4 = rand() % (2);
            int rng5 = rand() % (1000);
            size_t length = 120 * sizeof(char);
            char *buff = malloc(length);
            size_t cs = 8 * sizeof(char);
            char *tconst = malloc(cs);
            char *nconst = malloc (cs);
            if((rng + 1) > 99) snprintf(tconst, cs, "tf%d", rng+1);
            else if ((rng + 1) > 9) snprintf(tconst, cs, "tf0%d", rng+1);
            else snprintf(tconst, cs, "tf00%d", rng);
            if((rng2 + 1) > 99) snprintf(nconst, cs, "ta%d", rng2+1);
            else if ((rng2 + 1) > 9) snprintf(nconst, cs, "ta0%d", rng2+1);
            else snprintf(nconst, cs, "ta00%d", rng2);
            
            char *g = malloc(12 * sizeof(char));
            if(rng4 == 0) {
                snprintf(g, (12 * sizeof(char)), "%s", "actor");
            } else snprintf(g, (12 * sizeof(char)), "%s", "actress");
            
            
            snprintf(buff, length, "%s\t%d\t%s\t%s\t\\N\tcharacter%d",
                    tconst, rng3+1, nconst, g, rng5);
            fprintf(fratingsptr, buff);
            if(i < vTh-1) fprintf(fratingsptr, "\n");
            
            
        }
        
        //test principals
        
        
        
        
        
        
    }
    
    

    return 0;
}
