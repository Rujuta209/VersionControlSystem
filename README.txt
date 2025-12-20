Time-Travelling_File_System

This project is a simple version-controlled file system. 
It supports creating files, editing them, taking snapshots, rolling back and also gives system-wide analytics like recently modified files and biggest version trees.  

Assumptions

1. Each file has its own version tree starting at version ID 0.
2. Version IDs are unique per file and assigned sequentially, starting from 0.
3. Only snapshotted versions are immutable. Non-snapshot versions can still be modified.
4. RECENT_FILES ranks files by last modified time.
	◦	In case of a tie (same last modified time), files are ordered by operation count (earlier/lower count first).
5. BIGGEST_TREES ranks files by total number of versions.
	◦	In case of a tie (same number of versions), files are ordered by operation count (earlier/lower count first).
6. File names are unique and case-sensitive.
7. Custom HashMap, Heap, and Tree structures are implemented.


How to Run

On macOS / Linux:

-Use the provided shell script:
    ./run.sh

On Windows:

-Use the provided batch script:
    run.bat


Commands

CREATE <filename>  
  - Creates a new file with version 0, empty content, and an initial snapshot. 
  - Output:  
    <filename> created 
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "This file already exists" if a file with the same name is already created  

READ <filename>  
  - Prints the content of the current active version.  
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "Error: File not found" if the file doesn’t exist  

INSERT <filename> <content>  
  - Appends content. If active version is a snapshot -> makes a new version.  
    Otherwise -> directly updates it.  
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "Error: File not found" if the file doesn’t exist  
    - "Error: No content provided to insert" if no content given

UPDATE <filename> <content>  
  - Replaces the file’s content. Same snapshot logic as INSERT.  
  - Output:  
    <filename> updated
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "Error: File not found" if the file doesn’t exist  

SNAPSHOT <filename> <message>  
  - Marks current version as immutable and stores the given message.  
  - Output:  
    Snapshot taken (version X): <message>
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "Error: File not found" if the file doesn’t exist  
    - "Error: Active version X is already a snapshot" if already snapshoted before
    - "Error: No snapshot message provided" if no message provided

ROLLBACK <filename> [versionID]  
  - Switches the active version to a previous one.  
  - If versionID is given -> moves to that version.  
  - If not -> rolls back to the parent version.  
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "Error: File not found" if the file doesn’t exist  
    - "Error: Version_ID does not exist" if the given version ID is invalid  

HISTORY <filename>  
  - Shows all snapshot versions with their IDs, messages, and timestamps.  
  - Errors:  
    - "Error: No Filename mentioned" if no file name is given  
    - "Error: File not found" if the file doesn’t exist  

RECENT_FILES <num>  
  - Shows the <num> most recently modified files.  
  - If num > total files, just prints all files.  
  -If two files have the exact same last_modified timestamp, the file with the higher operation_id (i.e., the one created/modified later in program order) is chosen first. 
  - Errors:  
    - "Error: Please specify a number" if no number is given  
    - "Error: Please enter a positive number" if negative number or zero is given

BIGGEST_TREES <num>  
  - Shows the <num> files with the most versions.  
  - If num > total files, just prints all files.  
  -If two files have the same number of versions, the file with the higher operation_id (i.e., more recently modified/created) is chosen first.  
  - Errors:  
    - "Error: Please specify a number" if no number is given  
    - "Error: Please enter a positive number" if negative number or zero is given.

QUIT  
  - Terminates the program. 