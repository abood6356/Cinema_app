#pragma once
// One message per result code, so every screen shows the same wording.
#include <QString>
#include "cinema_app.h"

inline QString message_for(result r) {
    switch (r) {
    case OK:                return QStringLiteral("Done.");
    case FULL:              return QStringLiteral("Limit reached (or no free seats).");
    case NOT_FOUND:         return QStringLiteral("That item no longer exists.");
    case INVALID:           return QStringLiteral("Please check the values you entered.");
    case CLASH:             return QStringLiteral("Already in use (hall busy at that time, or name taken).");
    case SEAT_TAKEN:        return QStringLiteral("Someone already booked that seat.");
    case NOT_YOURS:         return QStringLiteral("This booking belongs to another customer.");
    case ALREADY_CANCELLED: return QStringLiteral("This booking is already cancelled.");
    }
    return QStringLiteral("Unknown result.");
}
