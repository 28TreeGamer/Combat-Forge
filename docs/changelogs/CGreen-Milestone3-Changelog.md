**Added**

- CharacterManager class for character creation, storage, selection, browsing, and removal.
- CharacterEditor class for character editing, attribute modification, and resource management.
- CombatManager class for managing combat simulations, participants, turns, rounds, and actions.
- MassSimulation class for automated large-scale combat simulations and combat statistics.
- Reusable ConsoleColor namespace for colored console output.
- Health, Stamina, and Mana progress bars.
- Combat resource consumption and regeneration.
- Character level, victory, defeat, total battle, and win rate tracking.
- Character level-up and level-down functionality.
- Maximum resource and attribute progression.
- Class-specific attribute progression bonuses.
- Post-combat resource recovery for victorious and defeated characters.
- Character progression reports displaying changes to levels, resources, and attributes.
- Player defeat messages.
- Read-only character browsing through View All Characters.

**Changed**

- Refactored TestingSandbox into dedicated classes with specific responsibilities.
- Removed TestingSandbox and its associated files.
- Moved program initialization and main menu control into main.cpp.
- Expanded ConsoleUI to handle additional character, resource, and combat displays.
- Separated console presentation from character management, character editing, and combat logic.
- Updated character retrieval and selection to use pointers.
- Updated combat participant selection to use pointers instead of indexes.
- Updated CombatAI to select actions based on available resources.
- Updated character lists, statistics, and combat displays to include character progression information.
- Updated console output to use newline characters instead of std::endl
- Improved class, function, and variable naming.
- Added and improved class descriptions and function comments.
- Added commented section dividers to organize related functions.
- Created Visual Studio filters to organize project files.
- Removed and archived development testing functionality.

**Input Validation and Error Handling**

- Improved numerical input validation using processed-character tracking and try/catch exception handling.
- Added pointer and index validation during character retrieval.
- Added nullptr validation and duplicate combat participant prevention.
- Added combat resource availability checks.
- Prevented invalid combat actions from advancing the current turn.
- Prevented resource values from exceeding their permitted limits.
- Added a minimum character level of one.
- Prevented progression penalties from reducing stats below their permitted minimums.
- Prevented temporary random opponents from receiving progression changes and reports.
- Prevented progression changes when combat is manually ended.
- Expanded confirmation input validation to accept Yes and No responses.
- Added color-coded error and warning messages.
- Resolved compilation and linker errors encountered during refactoring.

**Usability Improvements**

- Added colored menu headings, combat actions, outcomes, and simulation results.
- Added visual resource progress bars to character statistics and combat displays.
- Added character levels, combat records, and win rates to character lists.
- Added resource regeneration rates to character statistics.
- Added character levels to the selected character menu.
- Improved character creation and class selection flow.
- Added cancellation options during character creation.
- Added combat resource costs and insufficient resource warnings.
- Added confirmation before manually ending combat.
- Added character progression rules to the combat simulation menu.
- Improved the readability of large-scale combat simulation results.

**Testing**

- Tested existing functionality after refactoring TestingSandbox.
- Tested pointer-based character retrieval and selection.
- Tested character management and combat functionality.
- Tested combat resource consumption and regeneration.
- Tested resource-aware AI combat decisions.
- Tested character level-up and level-down functionality.
- Tested character progression reports and post-combat resource recovery.
- Tested character creation cancellation and read-only character browsing.
- Tested manual combat termination confirmation.
- Performed large-scale automated combat simulations to identify character class balancing issues.
- Continued testing input validation and error handling throughout development.

**Known Limitations**

- Character progression currently uses automatic level-ups and level-downs rather than experience points.
- Character classes require additional combat balancing.
- Primary attributes do not yet influence all intended combat mechanics.
- Resource regeneration rates are not yet influenced by character attributes.
- Combat accuracy, evasion, and critical hits are not implemented.
- Endless combat mode, enemy scaling, and boss enemies are not implemented.
- Large-scale combat simulations use a fixed number of battles per matchup.
- Additional combat statistics and result reporting are needed.
- Interactive combat does not currently have a maximum round limit.
- Character data is not saved between program executions.
- Additional input validation and regression testing are needed.