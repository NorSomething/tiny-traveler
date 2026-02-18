#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

double harvensine(double lat1, double lon1, double lat2, double lon2) {
    
    // distance between latitudes
    // and longitudes
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    // convert to radians
    lat1 = (lat1) * M_PI / 180.0;
    lat2 = (lat2) * M_PI / 180.0;

    // apply formulae
    double a = pow(sin(dLat / 2), 2) + pow(sin(dLon / 2), 2) * cos(lat1) * cos(lat2);
    double rad = 6371000; //earth rad in kms
    double c = 2 * asin(sqrt(a));
    
    return rad * c;
}

int parse_location(const char *json, double *lat, double *lon) {

    const char* lat_pointer = strstr(json, "latitude"); ///returns pointer

    lat_pointer = strchr(lat_pointer, ':'); //first colon
    lat_pointer++; //move past colon

    sscanf(lat_pointer, "%lf", lat); //getting lat

    const char* lon_pointer = strstr(json, "longitude");

    lon_pointer = strchr(lon_pointer, ':'); //second colon
    lon_pointer++;

    //sscanf(lon_pointer, "%lf", lon); //skips leading white spaces 

    if (sscanf(lon_pointer, "%lf", lon) != 1) {
        return 0;
    }
    else {
	    return 1;
	}
    return 0;
}

int main() {

    FILE *fptr;
    FILE *fWrite;

    char *s;
    int i;
    char temp[10000];
    char json_buffer[10000];

    json_buffer[0] = '\0'; //for no overflow but why?

    double lat, lon;

    //popen executes the command by creating a pipe between calling process => executes the command by passing it to a new func
    fptr = popen("termux-location -r once -p network", "r");

    //if sosmething goes wrong
    if (fptr == NULL) {
        perror("popen");
        return 1;
    }
    
    //reading output
    while (fgets(temp, sizeof(temp), fptr) != NULL) {
        strcat(json_buffer, temp);
    }

    pclose(fptr); //closing pipe

    parse_location(json_buffer, &lat, &lon);

    printf("Parsed Latitude : %f\n", lat);
    printf("Parsed Longitude : %f\n", lon);

    //hard coded lat logn to test harvensine
    double lat1 = 12.8611363, long1 = 77.6620978;
    double lat2 = 12.8612363, long2 = 77.6621978;

    double d = harvensine(lat1, long1, lat2, long2);
    printf("The distance is %.2f meters.\n", d);

    return 0;
}
