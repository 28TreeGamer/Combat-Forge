### Added
- Interactive character creation, storage, selection, editing, and removal.
- Character storage using a vector.
- Selected character management menu.
- Character resource and primary attribute displays.
- Character class assignment and management.
- Predefined Warrior, Ranger, and Mage character templates.
- Custom character creation and attribute configuration.
- Interactive resource management, regeneration, and restoration.
- Reusable Utilities class for input validation and console management.
- CombatSystem class for damage and healing calculations.
- CombatAI class for automated combat decisions.
- Random opponent generation.
- Two-player character combat simulations.
- Character versus character AI combat simulations.
- Character versus random opponent AI combat simulations.
- Turn-based combat and round progression.
- Recent combat action reporting.
- Combat victory, defeat, and manual termination handling.
- Optional base values for future combat calculations.

### Changed
- Separated menu displays from application functionality using the ConsoleUI class.
- Separated character selection from character stat display.
- Integrated attribute-based calculations for physical damage, magical damage, and healing.
- Implemented class-based weighted AI action selection.
- Adjusted AI healing probabilities based on current health.
- Preserved character resource changes after combat.
- Kept randomly generated opponents separate from user-created character storage.
- Removed remaining main menu placeholders.

### Input Validation and Error Handling
- Implemented reusable validation for integers, floats, strings, and confirmations.
- Implemented numerical range validation.
- Implemented exception handling using try-catch.
- Added handling for invalid input and numerical overflow.
- Added empty character list handling.
- Added combat participant selection validation.
- Prevented characters from fighting themselves.
- Prevented defeated characters from participating in combat.
- Prevented AI characters from healing at maximum health.
- Implemented damage and healing clamping.
- Added application-level exception handling.

### Usability Improvements
- Improved menu organization and navigation.
- Implemented consistent menu structures and return options.
- Added clearer input prompts and error messages.
- Allowed users to retry after entering invalid input.
- Added confirmation prompts for character removal.
- Implemented console clearing and pausing to improve readability.
- Added side-by-side character statistics during combat.
- Added displays for the current round, current turn, and recent combat actions.
- Added custom sword and wizard hat ASCII (Text Art) artwork to the main menu.
- Added developer attribution to the main menu.

### Testing
- Expanded system testing from 21 to 33 test functions.
- Updated existing tests for attribute-based combat calculations.
- Tested character creation, storage, selection, editing, and removal.
- Tested character class templates and random opponent generation.
- Tested physical damage, magical damage, and healing calculations.
- Tested damage and healing clamping.
- Tested AI action selection and class-based probabilities.
- Tested health-based AI healing behavior.
- Tested invalid input and error recovery throughout the application.
- Successfully verified all 33 system tests and 13 manual integration checks.

### Known Limitations
- Combat actions do not currently consume Stamina or Mana.
- Advanced combat calculations and balancing are not yet implemented.
- Resource progress bars are not yet implemented.
- Detailed combat result reporting is not yet implemented.
- Character data is not saved between application sessions.
