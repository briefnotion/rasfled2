// ***************************************************************************************
// *
// *    Core       | Everything within this document is proprietary to Core Dynamics.
// *    Dynamics   | Any unauthorized duplication will be subject to prosecution.
// *
// *    Department : (R+D)^2                        Name: panels.h
// *       Sub Dept: Programming
// *    Location ID: 856-45B
// *                                                      (c) 2856 - 2858 Core Dynamics
// ***************************************************************************************

#ifndef PANELS_H
#define PANELS_H

#include "../../imgui/imgui.h"

#include "fled_time.h"
#include "stringthings.h"
#include "screen4_helper.h"

// ---------------------------------------------------------------------------------------

class SCREEN4_PANELS
{
  public:

  //sdSysData.PANEL_CONTROL.

  // Main Screen
  int MAIN_DISPLAY_SCREEN = 0;
  // Screen:
  //  0 - Console
  //  1 - Automobile
  //  2 - ADSB
  //  3 - not coded
  //  4 - Logs
  //  5 - Dot Dot Dot
  //  6 - Terminal
  //  7 - Camera

  // Automobile
  bool AUTOMOBILE_DISPLAY_NOVA = false;
  bool AUTOMOBILE_DISPLAY_NOVA_SCREEN = true;
    // false - nova screen 1
    // true  - nova screen 2

  int  AUTOMOBILE_NOVA_2_SELECTION = 0;
  // 0 - Drive
  // 1 - P & T
  // 2 - Indicators
  // 3 - Engine
  // 4 - Other

  int AUTOMOBILE_DISPLAY_MID_TOP = 0;
  // 0 - Speed slow degen
  // 1 - Power Curve

  int AUTOMOBILE_DISPLAY_MID_BOTTOM = 0; 
  // 0 - Large Horizontal Bars
  // 1 - Unused
  // 2 - Temp Graph
  // 3 - Power Graph

  // ADSB
  bool ADSB_DISPLAY_TABLE = false;
  bool ADSB_DISPLAY_MAP = true;

  INT_MULTI_SELECT ADSB_ZOOM_MODE_SELECTION;
  // Selecion 0 - Aircraft
  //  0 = off
  //  1 = min
  //  2 = max
  // Selecion 1 - Driving
  //  0 = off
  //  1 = driving

  int ADSB_MAP_LOCATION_FOCUS = 0;
  // -2 - not on aircraft (counnter for toggle)
  // -1 - on gps_pos (counnter for toggle)
  //  0 - not specified
  //  1 - on gps_pos
  //  2 - on aircraft

  int ADSB_ZOOM_LEVEL = -1;
  bool ADSB_ZOOM_LEVEL_CHANGED = true;  // Used to determine if zoom level has changed
                                        // through the panels.

  bool ADSB_NORTH_UP = false;
  
  // Last Known Good Position
  DOUBLE_VEC2 LAST_KNOWN_GOOD_POSITION;
  bool MAP_CENTER_TO_LAST_KNOWN_POSITION = false;

  int TERMINAL_SELECTED = 0;
};


class PANEL
{
  private:
  bool REQUESTED = false;

  TIMED_IS_READY TIMER;

  public:

  SEARCH_STRING EXTRA;

  void request(unsigned long Time, int Linger_Time, string Description);
  void requested(unsigned long Time, bool &Requested);
  bool display();
};

// Contains Persistant display controls
class SCREEN4_PANEL_CONTROL
{
  private:

  // AKA: Screen Brightness
  //float INTENSITY = 1.0f; // Not sure if this is the best place for intensity.
                          //  Maybe it should just reside with the COLOR_SELECT.
                          //  Except, its a panel thing

  FLOAT_ON_OFF_AUTOMATIC INTENSITY;

  int ATONOMOUS = 1;
  // 0 - Off
  // 1 - On
  // 2 - Active

  TIMED_IS_READY DISABLE_CONSOLE_INPUT;
  bool CONSOLE_ENABLED = true;
  bool CONSOLE_DISABLE_SET_ON = false;
  
  // Set Panels
  void set_auto_temperature();
  void set_auto_malfunction();
  void set_auto_pressure();
  void set_auto_acceleration();

  void set_backup_camera();
  
  //void set_adsb_map();
  void set_adsb_map_min_distance();
  void set_adsb_map_max_distance();

  public:
  // Main Panel Shutdown Steps
  int shutdown_procedure_step = 0;
  //  0     = normal run mode
  // 10     = reboot
  // 20     = shutdown
  // >= 100 = main loop exit

  // Fonts
  ImFont* FONT_18;
  ImFont* FONT_57;
  ImFont* FONT_28;
  ImFont* FONT_100;
  ImFont* FONT_CONSOLE;
  // The console font in bold, italic and both.  nullptr (not loaded): the console draws with FONT_CONSOLE.
  ImFont* FONT_CONSOLE_BOLD = nullptr;
  ImFont* FONT_CONSOLE_ITALIC = nullptr;
  ImFont* FONT_CONSOLE_BOLD_ITALIC = nullptr;

  // Colors
  COLOR_COMBOS    COLOR_SELECT;     // All Working Colors

  // Main working panel
  SCREEN4_PANELS  PANELS;

  // Panel backups. When autonomouse takes control, a copy 
  //  of the normal working panels are stored here.  
  //  These panels are restored when autonoumous returns to 0 or 1
  SCREEN4_PANELS PANELS_BACKUP;

  // Panel Control variables from alert system coordinator
  PANEL AUTO_TEMPERATURE;
  PANEL AUTO_MALFUNCTION;
  PANEL AUTO_PRESSURE;
  PANEL AUTO_ACCELERATION;
  
  PANEL CAMERA_BACKUP;

  //PANEL ADSB_MAP;
  PANEL ADSB_MAP_MIN_DISTANCE;
  PANEL ADSB_MAP_MAX_DISTANCE;

  // CAMERA 
  //bool CAMERA_BACKUP_ON_SYSTEM = false;
  //bool CAMERA_BACKUP_ON_TOGGLE = false;

  // AUTO
  bool            AUTO_HAZARDS = false;   // Are exta anims running.
  int     AUTO_DOOR_OPEN_COUNT = 0;       // Amount of doors open.

  // OPEN WINDOWS
  bool DISPLAY_SPEED_WINDOW = false;
  bool DISPLAY_COMPASS_WINDOW = false;


  // Notation 
  string EXTRA;

  // Methods to enable or disable console input in case another 
  //  text input is necessary
  bool console_enabled(unsigned long Time);
  void console_disable();

  // Color Intensity
  void color_start(unsigned long Time);
  void color_set_initial_values(bool Automatic_On_or_Off, float Manual_Value, float Automatic_value);
  
  void color_set_manual_intensity(unsigned long Time, float Intensity);
  void color_set_automatic_intensity(unsigned long Time, float Intensity);
  void color_set_automatic(unsigned long Time, bool On_or_Off);
  
  float color_current_intensity();
  bool color_automatic_value();

  // Flags initiated from points other than alert system coordinator
  bool FLAG_AUTO_ACCELERATION_DECELERATION = false;

  // Autonomous Control
  int autonomous_state();
  void autonomous_on();
  void autonomous_off();

  // Activate the panels from alert system coordinator
  void activate(unsigned long Time);
};

// ---------------------------------------------------------------------------------------

#endif