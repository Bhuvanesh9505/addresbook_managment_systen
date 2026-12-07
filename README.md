# Address Book (C)

A simple console-based address book written in C. It lets you create, search, edit, delete and list contacts, and stores them in a plain-text file so they persist between runs.

## Features

- **Create** a contact with name, phone and email (with input validation)
- **Search** by name, phone number or email
- **Edit** the name, phone or email of an existing contact
- **Delete** a contact
- **List** all contacts in a formatted table, sorted alphabetically by name
- **Save and exit**: contacts are written to `contacts.txt`
- Contacts are **loaded automatically** from `contacts.txt` on startup

## Project Structure

| File          | Purpose                                                                 |
|---------------|-------------------------------------------------------------------------|
| `main.c`      | Entry point; shows the menu and dispatches to the operations            |
| `contact.c`   | Core logic: create, search, edit, delete, list, validation              |
| `contact.h`   | `Contact` and `AddressBook` structs, function declarations              |
| `file.c`      | Saving contacts to / loading contacts from `contacts.txt`               |
| `file.h`      | File I/O function declarations                                          |
| `populate.c`  | Optional dummy data (10 sample contacts) via `populateAddressBook()`    |
| `populate.h`  | Declaration for `populateAddressBook()`                                 |
| `contacts.txt`| Data file used for persistent storage                                   |

## Data Structures

```c
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];   // MAX_CONTACTS = 100
    int contactcount;
} AddressBook;
```

## Build and Run

Requires a C compiler such as GCC.

```bash
gcc main.c contact.c file.c populate.c -o addressbook
./addressbook
```

Run the program from the directory that contains `contacts.txt`, since the file is opened using a relative path.

## Usage

```
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit
Enter your choice:
```

| Option | What it does |
|--------|--------------|
| 1 | Prompts for name, phone and email. Each is validated and re-asked until valid. Phone and email must be unique. |
| 2 | Choose to search by name (partial match), phone (exact) or email (exact). Shows the first match. |
| 3 | Searches for a contact, then lets you change its name, phone or email. |
| 4 | Searches for a contact and deletes it. |
| 5 | Sorts contacts by name and prints them in a table. |
| 6 | Saves all contacts to `contacts.txt` and exits. |

> **Important:** Changes are only written to disk when you choose option **6**. Closing the program any other way loses unsaved changes.

## Input Validation

| Field | Rule |
|-------|------|
| Name  | Letters (A-Z, a-z) and spaces only, up to 29 characters |
| Phone | Exactly 10 digits; must not already exist in the address book |
| Email | Lowercase format `letters[digits][letters]@domain.ext` (e.g. `john@gmail.com`, `john123@gmail.com`); must not already exist |

## File Format (`contacts.txt`)

The first line holds the contact count prefixed with `#`. Each following line is one contact: `name,phone,email`.

```
#3
aazad,2222222222,aaz@g.c
bhuvanesh,0987654321,bhu@g.c
mahesh,1234567890,bhuvanesh@g.c
```

Because fields are comma-separated, names and emails should not contain commas.

## Known Limitations

- Email validation accepts lowercase letters only (no dots, underscores, hyphens or uppercase before the `@`, and a single `.` in the domain).
- Edit (option 3) does not re-run the validation or uniqueness checks used in Create.
- Create does not check whether the 100-contact limit (`MAX_CONTACTS`) has been reached.
- Search returns only the first matching contact.
- Name search is case-sensitive.
- `populateAddressBook()` is included but is not called from `main.c`; call it after `initialize()` if you want sample data.
- If `contacts.txt` is missing, the program prints "File not found" and starts with an empty address book; the file is created on the first save.

## Possible Improvements

- Validate edited fields the same way as new contacts
- Case-insensitive search and listing of all matches
- Prompt to save on exit, or autosave after each change
- Bounds checks on all `scanf` inputs and on the contact limit
- A `Makefile` for building
