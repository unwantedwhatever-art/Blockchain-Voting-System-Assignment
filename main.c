#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structures to organize our data
struct Candidate {
    int id;
    char name[50];
};

struct Voter {
    int id;
    char name[50];
    int has_voted;
};

struct Block {
    int voter_id;
    int candidate_id;
    int prev_hash;
    int hash;
};

// Arrays to store our "database"
struct Candidate candidates[10];
struct Voter voters[10];
struct Block blockchain[20];

int candidate_count = 0;
int voter_count = 0;
int block_count = 0;

// A simple hash function that links data together
int calculate_hash(int v_id, int c_id, int p_hash) {
    return (v_id * 11) + (c_id * 7) + p_hash;
}

void add_candidate() {
    printf("\nEnter Candidate ID: ");
    scanf("%d", &candidates[candidate_count].id);
    printf("Enter Candidate Name: ");
    scanf("%s", candidates[candidate_count].name);
    candidate_count++;
    printf("Candidate added successfully!\n");
}

void add_voter() {
    printf("\nEnter Voter ID: ");
    scanf("%d", &voters[voter_count].id);
    printf("Enter Voter Name: ");
    scanf("%s", voters[voter_count].name);
    voters[voter_count].has_voted = 0;
    voter_count++;
    printf("Voter registered successfully!\n");
}

void cast_vote() {
    int v_id, c_id, found_voter = -1;
    printf("\nEnter your Voter ID: ");
    scanf("%d", &v_id);
    printf("Enter Candidate ID you are voting for: ");
    scanf("%d", &c_id);

    // Validation: Check if voter exists and hasn't already voted
    for(int i = 0; i < voter_count; i++) {
        if(voters[i].id == v_id) {
            if(voters[i].has_voted == 1) {
                printf("Error: This ID has already cast a vote!\n");
                return;
            }
            found_voter = i;
            break;
        }
    }

    if(found_voter == -1) {
        printf("Error: Voter ID not found in system.\n");
        return;
    }

    // Creating the Blockchain Block
    blockchain[block_count].voter_id = v_id;
    blockchain[block_count].candidate_id = c_id;
    
    // Linking to the previous block's hash
    if(block_count == 0) {
        blockchain[block_count].prev_hash = 0; // Genesis block
    } else {
        blockchain[block_count].prev_hash = blockchain[block_count-1].hash;
    }
    
    // Generate this block's unique hash
    blockchain[block_count].hash = calculate_hash(v_id, c_id, blockchain[block_count].prev_hash);
    
    voters[found_voter].has_voted = 1;
    block_count++;
    printf("Vote recorded. Block #%d added to the chain!\n", block_count - 1);
}

void print_blockchain() {
    printf("\n--- SECURE BLOCKCHAIN LEDGER ---\n");
    for(int i = 0; i < block_count; i++) {
        printf("[Block %d] Voter:%d -> Candidate:%d | Hash:%d | PrevHash:%d\n", 
               i, blockchain[i].voter_id, blockchain[i].candidate_id, blockchain[i].hash, blockchain[i].prev_hash);
    }
}

void validate_chain() {
    if (block_count == 0) {
        printf("Chain is empty.\n");
        return;
    }
    for(int i = 1; i < block_count; i++) {
        if(blockchain[i].prev_hash != blockchain[i-1].hash) {
            printf("CRITICAL ERROR: Blockchain tampering detected!\n");
            return;
        }
    }
    printf("Verification Success: Blockchain integrity is intact.\n");
}

int main() {
    int choice;
    printf("VOTING MANAGEMENT SYSTEM (BLOCKCHAIN BASED)\n");
    while(1) {
        printf("\n1. Register Candidate\n2. Register Voter\n3. Cast Vote\n4. View Blockchain\n5. Verify Integrity\n6. Exit\nSelection: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: add_candidate(); break;
            case 2: add_voter(); break;
            case 3: cast_vote(); break;
            case 4: print_blockchain(); break;
            case 5: validate_chain(); break;
            case 6: exit(0);
            default: printf("Invalid option selected.\n");
        }
    }
    return 0;
}