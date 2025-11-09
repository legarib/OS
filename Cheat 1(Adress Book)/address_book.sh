#!/bin/bash
set -u

BOOK="address_book.csv"
BACKUP_DIR="./backups"
mkdir -p "$BACKUP_DIR"

# Ensure file exists & has header
ensure_book() {
  if [ ! -f "$BOOK" ] || [ ! -s "$BOOK" ]; then
    printf '%s\n' '"Name","Phone","Email"' > "$BOOK"
  fi
}

backup_book() {
  ts=$(date +%Y%m%d_%H%M%S)
  cp "$BOOK" "$BACKUP_DIR/address_book_$ts.csv"
}

# Helper to escape and quote CSV fields
csv_quote() {
  # usage: csv_quote "some text"
  local s="$1"
  s="${s//\"/\"\"}"   # escape double quotes by doubling them
  printf '"%s"' "$s"
}

# Search exact name (case-sensitive). Returns 0 if exists, leaves matching line(s) on stdout if asked.
find_by_name() {
  local name="$1"
  # awk: remove surrounding quotes from first field and compare exactly
  awk -F',' -v nm="$name" 'NR>1 {
      gsub(/^"|"$/,"",$1);
      if ($1==nm) print $0
  }' "$BOOK"
}

create_new() {
  read -p "This will erase existing address book. Are you sure? (y/N): " ans
  case "$ans" in
    [yY][eE][sS]|[yY])
      printf '%s\n' '"Name","Phone","Email"' > "$BOOK"
      echo "New address book created (header only)."
      ;;
    *) echo "Cancelled."; ;;
  esac
}

view_book() {
  if [ ! -s "$BOOK" ] || [ "$(wc -l < "$BOOK")" -le 1 ]; then
    echo "Address book is empty."
    return
  fi
  echo "---- Address Book ----"
  # print numbered lines skipping header
  tail -n +2 "$BOOK" | nl -w3 -s'. ' | while IFS= read -r line; do
    # parse CSV fields (simple CSV with quoted fields)
    name=$(echo "$line" | awk -F',' '{gsub(/^"|"$/,"",$1); print $1}')
    phone=$(echo "$line" | awk -F',' '{gsub(/^"|"$/,"",$2); print $2}')
    email=$(echo "$line" | awk -F',' '{gsub(/^"|"$/,"",$3); print $3}')
    # extract the nl prefix and the CSV content
    prefix="${line%% *}" # not strictly necessary; simpler below:
    printf "%s\n" "$line"   # original numbered CSV line (already contains quotes)
  done
  echo "----------------------"
  # better pretty print:
  echo
  tail -n +2 "$BOOK" | nl -w3 -s'. ' | while IFS= read -r numbered; do
    # separate the line number and CSV
    num="${numbered%%. *}"
    csv="${numbered#*. }"
    name=$(echo "$csv" | awk -F',' '{gsub(/^"|"$/,"",$1); print $1}')
    phone=$(echo "$csv" | awk -F',' '{gsub(/^"|"$/,"",$2); print $2}')
    email=$(echo "$csv" | awk -F',' '{gsub(/^"|"$/,"",$3); print $3}')
    printf "%2s) %-25s | %-15s | %s\n" "$num" "$name" "$phone" "$email"
  done
}

insert_record() {
  read -r -p "Enter Name: " name
  if [ -z "$name" ]; then echo "Name cannot be empty."; return; fi
  if [ -n "$(find_by_name "$name")" ]; then
    echo "A record with the name '$name' already exists. Use Modify instead."
    return
  fi
  read -r -p "Enter Phone: " phone
  read -r -p "Enter Email: " email
  # append quoted CSV line
  printf '%s,%s,%s\n' "$(csv_quote "$name")" "$(csv_quote "$phone")" "$(csv_quote "$email")" >> "$BOOK"
  echo "Record inserted."
}

delete_record() {
  read -r -p "Enter exact Name to delete: " name
  if [ -z "$name" ]; then echo "Name cannot be empty."; return; fi
  matches=$(find_by_name "$name")
  if [ -z "$matches" ]; then
    echo "No record found for '$name'."
    return
  fi
  echo "Found the following record(s):"
  echo "$matches" | awk -F',' '{gsub(/^"|"$/,"",$1); gsub(/^"|"$/,"",$2); gsub(/^"|"$/,"",$3); printf "%s | %s | %s\n",$1,$2,$3 }'
  read -r -p "Are you sure you want to delete? (y/N): " ans
  case "$ans" in
    [yY][eE][sS]|[yY])
      backup_book
      # Keep header, exclude matching names
      awk -F',' -v nm="$name" 'NR==1{print; next} {gsub(/^"|"$/,"",$1); if ($1!=nm) print $0 }' "$BOOK" > "$BOOK.tmp" && mv "$BOOK.tmp" "$BOOK"
      echo "Deleted record(s) for '$name'. Backup saved in $BACKUP_DIR."
      ;;
    *) echo "Cancelled." ;;
  esac
}

modify_record() {
  read -r -p "Enter exact Name to modify: " name
  if [ -z "$name" ]; then echo "Name cannot be empty."; return; fi
  matches=$(find_by_name "$name")
  if [ -z "$matches" ]; then
    echo "No record found for '$name'."
    return
  fi
  echo "Current record(s):"
  echo "$matches" | awk -F',' '{gsub(/^"|"$/,"",$1); gsub(/^"|"$/,"",$2); gsub(/^"|"$/,"",$3); printf "%s | %s | %s\n",$1,$2,$3 }'
  read -r -p "Enter new Name (leave empty to keep unchanged): " new_name
  read -r -p "Enter new Phone (leave empty to keep unchanged): " new_phone
  read -r -p "Enter new Email (leave empty to keep unchanged): " new_email

  backup_book
  # Build temp file: for matching rows substitute fields; otherwise print as-is
  awk -F',' -v nm="$name" -v nn="$new_name" -v np="$new_phone" -v ne="$new_email" '
    NR==1{print; next}
    {
      orig=$0
      field=$1
      gsub(/^"|"$/,"",field)
      if (field==nm) {
        # extract other fields stripped of surrounding quotes
        fn=$1; gsub(/^"|"$/,"",fn)
        fp=$2; gsub(/^"|"$/,"",fp)
        fe=$3; gsub(/^"|"$/,"",fe)
        if (nn=="") nn=fn
        if (np=="") np=fp
        if (ne=="") ne=fe
        # escape any double quotes by doubling them and print quoted csv
        gsub(/"/,"\"\"",nn); gsub(/"/,"\"\"",np); gsub(/"/,"\"\"",ne)
        printf "\"%s\",\"%s\",\"%s\"\n", nn, np, ne
      } else {
        print orig
      }
    }' "$BOOK" > "$BOOK.tmp" && mv "$BOOK.tmp" "$BOOK"
  echo "Record(s) for '$name' modified. Backup saved in $BACKUP_DIR."
}

# Main loop
ensure_book

while true; do
  echo
  echo "-----------------------------"
  echo "       Address Book Menu     "
  echo "-----------------------------"
  echo "1. Create new address book (reset)"
  echo "2. View address book"
  echo "3. Insert a record"
  echo "4. Delete a record"
  echo "5. Modify a record"
  echo "6. Exit"
  echo "-----------------------------"
  read -r -p "Enter your choice [1-6]: " ch
  case "$ch" in
    1) create_new ;;
    2) view_book ;;
    3) insert_record ;;
    4) delete_record ;;
    5) modify_record ;;
    6) echo "Goodbye!"; exit 0 ;;
    *) echo "Invalid choice. Please enter 1-6." ;;
  esac
done

