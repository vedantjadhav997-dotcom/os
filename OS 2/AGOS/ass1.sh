#!/bin/bash
echo "Enter to Address Book"
records="record.txt"   # File to store the records

# ----------- FUNCTION: ADD NEW RECORD ----------
input(){
    echo -n "Enter the ID " 
    read id

    # Check if ID already exists in record file
    if grep -q "$id" record.txt; then
        echo "'$id' already exist"
        return 1;
    fi 

    echo "enter the name"
    read name

    # Validate phone number (10 digits, not starting with 0)
    echo -n "ENTER the phone number 10 digits"
    read phone
    case "$phone" in
        [1-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]);;
        *) phone=0; echo "invalid number" ; return 1;;
    esac

    echo "enter the address"
    read add

    # Validate pincode (6 digits)
    echo -n "enter the pincode 6 digits"
    read pincode
    case "$pincode" in
        [1-9][0-9][0-9][0-9][0-9][0-9]);;
        *) pincode=0; echo "invalid pincode" ; return 1;;
    esac

    # Store data in proper format
    record="$id|$name|$phone|$add|$pincode"

    echo "Entered Record Successfully"
    echo "$record" >> record.txt  # Append record to file
}

# ----------- FUNCTION: VIEW ALL RECORDS ----------
view(){
    cat record.txt    # Display all records
}

# ----------- FUNCTION: SEARCH RECORD ----------
search(){
    echo -n "Enter the ID "
    read id

    # Check record exists
    if grep -q "$id" record.txt; then
        grep "$id" record.txt   # Print matching line
    else
        echo "'$id' record not found"
    fi
}

# ----------- FUNCTION: DELETE RECORD ----------
delete(){
    echo -n "Enter the ID " 
    read id

    # Find the record to delete
    todel="$(grep -w "$id" record.txt)"

    touch temp.txt  # Temporary file

    # Copy all lines except the one to be deleted
    while IFS=read -r line; do
        if [ "$line" = "$todel" ]; then
            continue
        fi
        echo "$line" >> temp.txt
    done < record.txt

    mv temp.txt record.txt  # Replace original file
    echo "'$todel' deleted successfully"
}

# ----------- FUNCTION: MODIFY RECORD ----------
modify(){
    echo -n "Enter the ID "
    read id

    # Store old record to remove
    todel="$(grep -w "$id" record.txt)"

    echo "enter the name"
    read name

    echo -n "ENTER the phone number 10 digits"
    read phone
    case "$phone" in
        [1-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9][0-9]);;
        *) phone=0; echo "invalid number" ; return 1;;
    esac

    echo "enter the address"
    read add

    echo -n "enter the pincode 6 digits"
    read pincode
    case "$pincode" in
        [1-9][0-9][0-9][0-9][0-9][0-9]);;
        *) pincode=0; echo "invalid pincode" ; return 1;;
    esac

    # New updated record
    record=($id"|"$name"|"$phone"|"$add"|"$pincode)

    touch temp.txt

    # Remove old record
    while IFS=read -r line; do
        if [ "$line" = "$todel" ]; then
            continue
        fi
        echo "$line" >> temp.txt
    done < record.txt

    mv temp.txt record.txt
    echo "${record[@]}" >> record.txt  # Add modified record
}

# ----------- MAIN MENU -----------
while true; do
    echo "=============================="
    echo "Please enter required operation"
    echo "1. Add a record"
    echo "2. View all records"
    echo "3. Search records"
    echo "4. Delete a record"
    echo "5. Modify a record"
    echo "0. Exit"
    echo "=============================="
    echo -n "Enter your choice: "
    read choice

    case "$choice" in
        1) input ;;   # Call input function
        2) view ;;    # Call view function
        3) search ;;  # Call search function
        4) delete ;;  # Call delete function
        5) modify ;;  # Call modify function
        0) echo "exiting..." 
           break;;
        *) echo "Invalid syntax" ;;
    esac
done
