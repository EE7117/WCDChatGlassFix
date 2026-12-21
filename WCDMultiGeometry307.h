#ifndef WCD_MULTI_GEOMETRY_307_H
#define WCD_MULTI_GEOMETRY_307_H
#include <math.h>
#include <stdbool.h>

// All dimensions in the original toolbar's coordinates. Reserve the home
// indicator even if the bar is still moving and safeAreaInsets is zero.
typedef struct { double x, y, width, height; } WCDMultiRect307;
typedef struct {
    WCDMultiRect307 group, trash, hit[5];
} WCDMultiLayout307;

static inline bool multiPlan307(double width, double height, double left, double right,
                                double bottom, unsigned count, WCDMultiLayout307 *out) {
    if (!out || count < 3 || count > 5 || !isfinite(width + height + left + right + bottom) ||
        left < 0 || right < 0 || bottom < 0 || height > 160 || width > 3000) return false;
    double w = width - left - right, h = height - bottom;
    if (w < 254 || h < 44) return false;
    double diameter = floor(fmin(60, fmax(44, h - 4)));
    double total = fmin(490, w - 2 * (w < 350 ? 10 : 16));
    double gap = w < 350 ? 8 : 12;
    double x = left + floor((w - total) / 2), y = floor((h - diameter) / 2);
    double group = total - gap - diameter;
    if (group < (count - 1) * (count == 5 ? 44 : 54)) return false;
    *out = (WCDMultiLayout307){ .group = {x,y,group,diameter},
        .trash = {x+total-diameter,y,diameter,diameter} };
    for (unsigned i=0; i<count-1; ++i) {
        double a = round(group*i/(count-1)), b = round(group*(i+1)/(count-1));
        out->hit[i] = (WCDMultiRect307){x+a,y,b-a,diameter};
    }
    out->hit[count-1] = out->trash;
    return true;
}
#endif
