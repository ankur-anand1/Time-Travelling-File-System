# Time-Travelling File System
In this project I have implemented a simplified, in-memory version control system inspired by Git. 

***
### Compilation procedure
I named this time travelling File System as `MyGit`. To begin the program the following command must be entered in the terminal.
```bash
chmod +x compile.sh
```
After running this command once, the file is permanently marked as executable, and you can run it anytime using:
```bash
./compile.sh
```
**Note:** I have added the command clang++ to create the executable as per my system (MacOS), it could be changed to g++ if on Windows.
On succesful execution the following prompt appears:
```bash
Compilation Succesful
Run with ./MyGit
```
else if the compilation fails, this prompt is displayed on the terminal:
```bash
Compilation failed
```
On successful compilation type `./MyGit` to enter into the program. The start of program displays:
```bash
Welcome to MyGit
Type EXIT to quit the program
```

## Core Operations and Usage of the program
Each line begins with 
```bash
>> 
```
The following are the core operations supported by the program:
* ### Creating a file
    
    ```bash
    CREATE <filename>
    ```
    **Assumptions**: 
    * The filename must contain ASCII characters from value 44 `,` to value 122 `z`. These include:
        * `,` `-` `.` `/` 
        * `0` to `9`
        * `:` `;` `<` `=` `>` `?` `@`
        * `A`to `Z`
        * `[` `\` `]` `^` `_` `` ` ``
        * `a` to `z`
    * The filename must be unique for each file.
    * The filename does not have any space.
    * Filename should have atleast one of the characters mentioned above.
* ### Reading the contents of a file
    ```bash
    READ <filename>
    ```
    Error handling is implemented if the command `CREATE <filename>` has not been ran for this file before(this means that any such filename does not exist in the file system).
* ### Inserting(appending) the content in a file
    ```bash
    INSERT <filename> <content>
    ```
    There is no restriction on the content which is appended.

    Error handling is implemented if the command `CREATE <filename>` has not been ran for this file before(this means that any such filename does not exist in the file system).
* ### Updating the file content
    ```bash
    UPDATE <filename> <content>
    ```
    This command is different from the insert command in the way that it erases the existing content of the file and then adds `<content>` to the file.
    
    Error handling is implemented if the command `CREATE <filename>` has not been ran for this file before(this means that any such filename does not exist in the file system).
* ### Snapshoting a version of a file
    ```bash
    SNAPSHOT <filename> <message>
    ```
    **Assumptions:** 
    * The message must have atleast one character other than whitespace.
    * The leading whitespace of the message is ignored.
    * The root of every file is snapshotted with the message *Initial Snapshot*

    Error handling for snapshotting a already snapshotted version and having empty message is implemented.

    Error handling is implemented if the command `CREATE <filename>` has not been ran for this file before(this means that any such filename does not exist in the file system).
* ### Rollbacking to a previous version
    ```bash
    ROLLBACK <filename> [versionID]
    ROLLBACK <filename>
    ```
    For the first command:

    The `versionID` must be a non-negative integer and must exist within that file, and the filename should also be there is the filesystem (meaning that it should have been created by some previously by the `CREATE <filename>` command).The error handling is implemented for all these.

    For the second command:

    The num may be skipped as passing a parameter, in this case the rollback happens to the parent of the `active_version`.

    The following is displayed when the parent of `active_version` does not exist, it means that the root of the file is itdelf currently the `active_version`.
    ```bash
    Invalid command! The parent of the active version does not exist
    ```
    
* ### History of a file
    ```bash
    HISTORY <filename>
    ```
    This displays the history of the all the versions which are in th e path from the `active_version` to the root of the file tree.

    **Assumptions:**
    * The details of `active_version` are not displayed if the version is not a snapshot yet.
    * The chronological order followed while displaying the version details is(lets assume that the `active_version` is snapshotted):
        ```bash
        Details of active_version
        Details of parent(active_version)
        Details of parent(parent(active_version))
        .....
        Details of root
        ```
    The following details are displayed:
    ```bash
    Version ID: Time Created: Time Snapshotted: Snapshot Message: 
    ```
* ### System Wide Analytics - first num recent files
    ```bash
    RECENT FILES [num]
    ```
    num must be a non-negative integer and error handling has been implemented to ensure that.

    Lists files in descending order of their last modification time restricted to the first num entries.
* ### System Wide Analytics - first num files having the most no of versions
    ```bash
    BIGGEST TREES [num]
    ```
    num must be a non-negative integer and error handling has been implemented to ensure that.

    Lists files in descending order of their total version count restricted to the first num entries.
* ###Exiting the program
    ```bash
    EXIT
    ```
    This commands exits the program.

Anything else entered that does not have the above mentioned commands as its prefix is handled by displaying unknown command.


***
### Learnt `ctime` library of C++
For working with timestamps I learnt the fundamentals of `ctime` library. 


***
### Implemented a simple vector based hash map for `version_id` mapping
The requirements for the hash map were to store a index for each new version, also as the project doesn't cover any command for deleting a version of a file, so I implemented a simple class `version_hash_map` which managaed vector of pointers to `TreeNode`.

***
### String based hashing for file lookup

The hashing which I have used is inspired from the decimal representation of numbers which is unique. 

Let the string have n characters and be denoted by: $a_0a_1a_2.....a_{n-1}$
Then the hash value is calculated as follows:
$ 
hash\_value = (v_0\times p^0 + v_1\times p^1 + v_2\times p^2 + v_3\times p^3 + ..... + v_{n-1}\times p^{n-1})\%MOD
$
where,
$v_i=a_i-','+1$
$MOD=size\ of\ vector(hash table)$
The ASCII value of `,` is subtracted from each character so that they start from 1. Note that +1 was added so that the collision of file named `,` and `,,` could be avoided. (As both would evaluate to 0 in that case).  
#### Collision analysis and handling 
Due to the property of our hashing two strings can never have the `hash_value` if don't apply modulus operation. But that would require a infinite sized vector in the worst case. Thus collision will happen only due to the limitation of the size of hash table available. For the current project I have kept the size of the hash table as `MOD=100003`. 
This means that the probability of the collsion of two random filenames for the current hash_map is $\frac{1}{100003}$
Even in this case the hash table is implemented as a vector of vector which will store both the files without any overwriting or lose of information.

The hash table is implemented as 
```cpp
vector<vector<pair<File*,string>>>
```
here, `File*` is the pointer object to file and `string` is the filename of the associated file. 
***
### Time complexity analysis of the `File` lookup (after implementing string hashing)
* **Worst Case**
    
    Even with such a low probability of collision, the worst case time complexity of the file lookup is still $O(n\times m)\ where$ $n=number\ of\ files$ $ m=string\ length\ of\ the\ largest\ filename$
    In the worst case, all the files end up having the `hash_value` and getting mapped to a single index, subsequently the search takes a linear time now which that vector(which is inside the outer vector).

* **Average case**

    On average it is reasonably fair to assume that the each file has a unique outer index. This means that the look up will take a constant time $O(n_1)$ which is essentially $O(1)$. This constant time includes: $n_1 = operations\ needed\ to\ calculate\ hash\ value\ from\ the\ filename$ 

    There is some additional constant time also which is required for value access from index in a vector.
***
