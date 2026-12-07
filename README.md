                                                                                                              
 mmmmmm                        mm                               mmmm   mm                                  mm 
 ##""""#m                      ##                    ##       ##""""#  ##                                  ## 
 ##    ##   m####m    m#####m  ## m##"    m####m   #######   ##"       ##m####m   m####m    ##m####   m###m## 
 ######"   ##"  "##  ##"    "  ##m##     ##mmmm##    ##      ##        ##"   ##  ##"  "##   ##"      ##"  "## 
 ##        ##    ##  ##        ##"##m    ##""""""    ##      ##m       ##    ##  ##    ##   ##       ##    ## 
 ##        "##mm##"  "##mmmm#  ##  "#m   "##mmmm#    ##mmm    ##mmmm#  ##    ##  "##mm##"   ##       "##mm### 
 ""          """"      """""   ""   """    """""      """"      """"   ""    ""    """"     ""         """ "" 
                                                                                                              
                                                                                                              
PocketChord is a small MIDI controller for playing chords, in-key melodies, and normal piano notes on a computer. I wanted to be able to pick a key and try out a melody/chord progression when I was on the go, without having to stop and work out all the notes first. In chord mode (C), the first seven buttons each play a chord in that key. In in-key mode (IK), those same buttons play one note each. Piano mode gives me all twelve notes, and the OLED screen tells me what I picked.
Watch the PocketChord project demo on YouTube


How it works
The circuit is pretty simple. Each of the 15 switches is connected to the Teensy 4.1, and pressing it shorts it to ground. I used INPUT_PULLUP to avoid having to use resistors for each switch. The 128 × 64 OLED communicates to the Teensy over I²C at address 0x3C.
In the loop, I read all the buttons and compare each one to what it was doing the last time through. If it went from HIGH to LOW, I send a note-on. If it went back to HIGH, I send a note-off. The check is for the change in button state, so holding a button down doesn’t keep starting the note. I also added a 5 ms delay in the loop to help with switch bounce.
In the program, I check/set the settings buttons first, holding down KEY to pick the key or MODE to pick major or minor. With both down, I can switch between triads, sevenths, and ninths. C2 cycles through the playing modes. Admittedly I changed the UX/UI for changing the music-related settings after I designed the hardware, and things like having 2 buttons labeled MODE are byproducts of those changes. 
When in C or IK modes, the last five note buttons are reserved for settings. In piano mode I can use all twelve, from MIDI 60 through 71. The Teensy on channel 1 at velocity 100. This is something that I would like to be able to change in a future revision, maybe using a pressure sensitive switch or pad. 
How the code builds chords
The pitch math starts at middle C (MIDI 60.) Every semitone adds 1 to that number. If I pick D, the code starts at 62 because D is two semitones up from C (big brain math, I know). From there, it adds the number of semitones needed for each note in the scale.
Scale
Semitones from the starting note
Major
0, 2, 4, 5, 7, 9, 11
Natural minor
0, 2, 3, 5, 7, 8, 10

sendScaleNote() starts with the major scale. If I picked natural minor, it moves the third, sixth, and seventh notes down a semitone. The code counts scale positions from 0 (relative to the selected key), so in C major C is 0, D is 1, and E is 2.
Problems I ran into and what I learned
The musical math was the hardest part. The button I’m pressing and the note it plays can be two different things. For example, the C# button plays C# in piano mode. If I’m in chord mode in C major, that same button means “give me the second chord in the key,” which starts on D. What helped was splitting it into two jobs. chordOn() picks which notes of the scale to use, and sendScaleNote() works out the MIDI number for each one. 
The other hard part was learning KiCad, especially routing. I thought the autorouter would save me time, but I didn’t like the routes it gave me, and I ended up doing the whole board by hand. 
Within a few days after posting the project demo online, I’ve had multiple people reaching out wanting to build a PocketChord. Over winter break, I plan to optimize some of the code (since there are a lot of if/else/elif statements), and tidy up the 3d printed enclosure before I let the floodgates open. 

