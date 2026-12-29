# student-records

## Interview question

**How would you move this from a text file to a database without rewriting the menu?**

Keep the menu and the record struct as they are, and replace the two functions that load and save the file with functions that read and write rows through the database. The menu code never needs to know where the records live, which is the reason to keep the storage layer in its own functions in the first place.

