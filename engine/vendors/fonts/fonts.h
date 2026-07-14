#pragma once

#define ICON_MIN_MY 0xe000
#define ICON_MAX_MY 0xe006  // dont forget to update this each time you add a new icon

#define ICON_MY_ADD_NEW   "\xee\x80\x80"
//#define ICON_MY_ADD_NEW   u8"\uE000"
#define ICON_MY_REMOVE    "\xee\x80\x81"
#define ICON_MY_LOAD      "\xee\x80\x82"
#define ICON_MY_SAVE      "\xee\x80\x83"
#define ICON_MY_SKY       "\xee\x80\x84"
#define ICON_MY_TERRAIN   "\xee\x80\x85"
#define ICON_MY_TEST      "\xee\x80\x86"

//The most useful first icons are :
//Add
//Delete
//Save
//Load
//Terrain
//Sky
//Light
//Camera
//Play
//Settings
//These cover 90 % of editor UI actions.