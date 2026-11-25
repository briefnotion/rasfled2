// ***************************************************************************************
// *
// *    Core       | Everything within this document is proprietary to Core Dynamics.
// *    Dynamics   | Any unauthorized duplication will be subject to prosecution.
// *
// *    Department : (R+D)^2                        Name: gps_exchange.h
// *       Sub Dept: Programming
// *    Location ID: 856-45B
// *                                                      (c) 2856 - 2858 Core Dynamics
// ***************************************************************************************

#ifndef GPS_EXCHANGE_H
#define GPS_EXCHANGE_H

// Hands the current GPS position to other programs (vtweather) by writing a small json file.
//
// The file lives in memory, not on the SD card:  /dev/shm is a RAM drive that every Linux has.
// Writing a file every second all day would wear a flash card out, and in RAM it costs nothing.
// It is emptied by a reboot, which is fine for a live position.
//
// Other programs only read the file.  It is written to a temporary file first and then renamed
// over the real one.  A rename is all or nothing, so a reader never sees half a file.
//
// This file only uses standard header files so it can be tested on its own.
// A failed write is quietly ignored.  Nothing in here may ever stop or slow the program.
//
// Use:   gps_exchange_write(CURRENT_POSITION);
//        once for each new GPS fix.  (NMEA::process calls it in the $GNGGA block.)
//
// What is in the file:
//
//   version        1.  Counts up if the layout of this file ever changes.
//   seq            Counts up by one with every write.  Changes even if the clock does not.
//   written_unix   Time of the writing, seconds since 1970 (this computer's clock).
//   gps_time_unix  Time of the fix according to the GPS satellites, seconds since 1970.
//   fix            true when the position is good.  When false, lat and lon are the last known.
//   lat, lon       Degrees, north and east are positive.
//   altitude_m     Meters.
//   speed_kmph     Kilometers per hour.
//   heading_deg    Direction of travel, degrees 0 to 359.9, true north.  Only means something
//                    while moving.
//   heading_valid  true when moving, the same rule the compass on the screen uses.
//   satellites     Number of satellites used.
//   hdop           Horizontal dilution of precision.  Under 2 is good.

// Standard Header Files
#include <chrono>
#include <cmath>
#include <cstdio>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>

// -------------------------------------------------------------------------------------

// Where the file goes.  Programs reading it must use the same path.
inline const std::string GPS_EXCHANGE_FILE = "/dev/shm/exchange/gps.json";

// -------------------------------------------------------------------------------------

// A number as text for the file.  A dot always, never a comma, whatever the language of the
// computer is set to.  Never "nan" or "inf", which are not json.
inline std::string gps_exchange_number(double Value, int Decimals)
{
  if (std::isfinite(Value) == false)
  {
    Value = 0.0;
  }

  std::ostringstream text;
  text.imbue(std::locale::classic());
  text << std::fixed << std::setprecision(Decimals) << Value;
  return text.str();
}

// An angle brought to 0 up to 360, one decimal.  The heading in the position can run past 360
// or below 0 (the track assist keeps turns smooth).
inline double gps_exchange_heading(double Degrees)
{
  if (std::isfinite(Degrees) == false)
  {
    return 0.0;
  }

  double wrapped = std::fmod(Degrees, 360.0);
  if (wrapped < 0.0)
  {
    wrapped = wrapped + 360.0;
  }

  wrapped = std::round(wrapped * 10.0) / 10.0;
  if (wrapped >= 360.0)
  {
    wrapped = 0.0;
  }

  return wrapped;
}

// -------------------------------------------------------------------------------------

// Write the position.  True if the file was written.
//
// Position is a GLOBAL_POSITION_DETAILED.  It is a template so this file does not need the rest
// of the program, but the members it reads have to exist with these names.
template <class POSITION>
bool gps_exchange_write(POSITION &Position, const std::string &Path = GPS_EXCHANGE_FILE)
{
  static unsigned long long sequence = 0;
  sequence = sequence + 1;

  const double written_unix = std::chrono::duration<double>(
                                std::chrono::system_clock::now().time_since_epoch()).count();

  const bool fix = Position.VALID_GPS_FIX && Position.VALID_COORDS;

  std::ostringstream json;
  json.imbue(std::locale::classic());
  json << "{\n";
  json << "  \"version\": 1,\n";
  json << "  \"seq\": " << sequence << ",\n";
  json << "  \"written_unix\": " << gps_exchange_number(written_unix, 3) << ",\n";
  json << "  \"gps_time_unix\": " << gps_exchange_number(Position.UNIX_EPOC_NMEA_TIME, 3) << ",\n";
  json << "  \"fix\": " << (fix ? "true" : "false") << ",\n";
  json << "  \"lat\": " << gps_exchange_number(Position.LATITUDE, 7) << ",\n";
  json << "  \"lon\": " << gps_exchange_number(Position.LONGITUDE, 7) << ",\n";
  json << "  \"altitude_m\": " << gps_exchange_number(static_cast<double>(Position.ALTITUDE.meters_val()), 1) << ",\n";
  json << "  \"speed_kmph\": " << gps_exchange_number(static_cast<double>(Position.SPEED.val_kmph()), 1) << ",\n";
  json << "  \"heading_deg\": " << gps_exchange_number(gps_exchange_heading(static_cast<double>(Position.TRUE_HEADING.VALUE)), 1) << ",\n";
  json << "  \"heading_valid\": " << (Position.VALID_TRACK ? "true" : "false") << ",\n";
  json << "  \"satellites\": " << Position.SATILITE_COUNT << ",\n";
  json << "  \"hdop\": " << gps_exchange_number(static_cast<double>(Position.HDOP), 1) << "\n";
  json << "}\n";
  const std::string text = json.str();

  // The folder, the last part of the path.  /dev/shm is always there, the folder in it may not be.
  const std::string::size_type slash = Path.rfind('/');
  if (slash != std::string::npos && slash > 0)
  {
    mkdir(Path.substr(0, slash).c_str(), 0755);
  }

  // Write beside the real file, then rename it over.
  const std::string temp_path = Path + ".tmp";
  std::FILE *file = std::fopen(temp_path.c_str(), "w");
  if (file == nullptr)
  {
    return false;
  }

  const std::size_t written = std::fwrite(text.data(), 1, text.size(), file);
  const int closed = std::fclose(file);
  if (written != text.size() || closed != 0)
  {
    std::remove(temp_path.c_str());
    return false;
  }

  if (std::rename(temp_path.c_str(), Path.c_str()) != 0)
  {
    std::remove(temp_path.c_str());
    return false;
  }

  return true;
}

// -------------------------------------------------------------------------------------

#endif
