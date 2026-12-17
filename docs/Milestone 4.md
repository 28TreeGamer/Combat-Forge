## **Overview**

The focus of Milestone 4 was completing the remaining features of Combat Forge, improving application organization, addressing feedback, and preparing the project for its final release.

## **Final Features and Improvements**

### **Character Saving and Loading**

- Implemented automatic saving and loading of character data.    
- Added persistent storage for character names, classes, levels, combat records, resources, and attributes.    
- Added automatic saving after character creation, modification, removal, and completed combat progression.    
- Added the ability to delete all saved characters.    
- Added error handling for unsuccessful save and load operations.  

### **Character Class Balancing**

- Adjusted the starting resources, regeneration rates, and attributes of the Warrior, Ranger, and Mage classes.    
- Refined combat AI action probabilities to better represent each character class.    
- Conducted millions of simulated battles to evaluate and refine class balancing.    
- Increased the number of battles per matchup to evaluate consistency across multiple simulations.    
- Maintained the intended strengths and weaknesses of each character class at level one.    

Further testing revealed balancing issues at higher character levels. Additional character progression balancing was moved into the project backlog.

### **Mass Combat Simulation Improvements**

- Added a configurable character level for mass combat simulations.    
- Reused the existing character progression system to prepare higher-level combat participants.   
- Conducted additional simulations at character levels one through five to evaluate progression balancing.    

### **Enemy Level Scaling**

- Implemented level scaling for randomly generated opponents.    
- Random opponents can generate between two levels below and one level above the player's current level.    
- Random opponents cannot generate below level one.    
- Reused the existing character progression system to increase enemy resources and attributes.    
- Random opponents have their resources fully restored before combat begins.    

## **Code Refactoring**

- Combined smaller classes into header-only files where separate implementation files were unnecessary.    
- Combined character class and combat action enumerations into .`EnumLibrary.h`    
- Removed unnecessary file dependencies.    
- Added reusable decimal formatting to the Utilities class.    
- Reduced repetitive resource display code within the ConsoleUI class.    

## **Bug Fixes and Stability**

- Improved error handling during character saving and loading.    
- Prevented unsuccessful save operations from leaving character modifications in memory.    
- Corrected resource modification and maximum resource editing behavior.    
- Removed redundant resource modification options.    
- Resolved compiler warnings and code messages.    

## **User Experience Improvements**

- Added persistent character data between application sessions.    
- Added the ability to cancel character creation.    
- Added the ability to remove all characters and start the application fresh.    
- Improved confirmation messages when modifying character resources and stats.    
- Improved consistency across resource displays and progress bars.    
- Maintained consistent console colors, spacing, and menu layouts.    
- Improved random combat encounters through enemy level scaling.    
- Improved combat balance between the character classes at level one.