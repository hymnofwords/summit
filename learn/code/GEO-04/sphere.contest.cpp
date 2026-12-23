#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// distance along the surface of a sphere between two places given as latitude and longitude in degrees
double greatCircle(double lat1, double lon1, double lat2, double lon2, double radius) {
    const double k = numbers::pi / 180;
    double a = lat1 * k, b = lat2 * k, d = (lon2 - lon1) * k;
    double across = hypot(cos(b) * sin(d), cos(a) * sin(b) - sin(a) * cos(b) * cos(d));
    double along = sin(a) * sin(b) + cos(a) * cos(b) * cos(d);
    return radius * atan2(across, along);               // accurate for near and opposite points
}
// [endregion]
int main() {
    double a, b, c, d;
    cin >> a >> b >> c >> d;
    printf("%.4f\n", greatCircle(a, b, c, d, 6371));
}
