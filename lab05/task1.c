#include <stdio.h>
#include <math.h>

int cartesian_to_polar(const double *x, const double *y, double *r, double *phi) {
    if (x == NULL || y == NULL || r == NULL || phi == NULL) {
        return 1;
    }

    if (isnan(*x) || isnan(*y) || isinf(*x) || isinf(*y)) {
        return 1;
    }

    *r = hypot(*x, *y);
    *phi = atan2(*y, *x);

    return 0;
}

int main(void) {
    double x = 3.0;
    double y = 4.0;
    double radius = 0.0;
    double angle_rad = 0.0;

    int status = cartesian_to_polar(&x, &y, &radius, &angle_rad);

    if (status == 0) {
        printf("Dekartovi koordynaty: X = %.2f, Y = %.2f\n", x, y);
        printf("Poliarni koordynaty:   R = %.4f, phi = %.4f rad\n", radius, angle_rad);
    } else {
        printf("Pomylka: nekorektny vkhidni parametry abo NULL-pokazhchyk.\n");
        return 1;
    }

    return 0;
}