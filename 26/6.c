#include <stdio.h>
#include <string.h>
#include "input.c"

const unsigned long MAX_NEIGHBORS = 4;

void add_to_lookup(unsigned long* lookup, unsigned long id, unsigned int neighbor) {
    size_t index = (id - 1) * MAX_NEIGHBORS;
    unsigned int val = 0;
    for (size_t i = 0; i < MAX_NEIGHBORS; ++i) {    
        val = lookup[index+i];
        if (val == neighbor) return;
        if (val != 0) {
            if (i + 1 == MAX_NEIGHBORS) puts("SHOULD NOT HAPPEN!");
            continue;
        }
        lookup[index+i] = neighbor;
        return;
    }
}

void print_lookup(unsigned long* lookup, size_t size) {
    for (size_t i = 0; i < size; i+=4) {
        printf("%lu-%lu,%lu,%lu,%lu\n", i/4 + 1, lookup[i], lookup[i+1], lookup[i+2], lookup[i+3]);
    }
}

void print_grid(unsigned long* grid, size_t a) {
    for (size_t i = 0; i < a*a; ++i) {
        if (i % a == 0) {
            printf("\n");
        }
        printf("%lu", grid[i]);
        if (i % a != a - 1) {
            printf("--");
        }
    }
    puts("");
}

void get_corner_and_his_neighbors(unsigned long* fill, unsigned long* lookup, size_t size) {
    for (size_t i = 0; i < size; i+=4) {
        // if current id has only two neighbors
        if (lookup[i+2] == 0 && lookup[i+3] == 0) {
            fill[0] = i/4 + 1; // corner id
            fill[1] = lookup[i]; // neighbor 1 id
            fill[2] = lookup[i+1]; // neighbor 2 id
            return;
        }
    }
}

size_t get_neighbors(unsigned long* fill, unsigned long* lookup, unsigned long id) {
    size_t count = 0;
    size_t idx = (id - 1) * MAX_NEIGHBORS;
    unsigned long neighbor_id = 0;
    for (size_t i = 0; i < MAX_NEIGHBORS; ++i) {
        neighbor_id = lookup[idx + i];
        fill[i] = neighbor_id;
        if (neighbor_id != 0) ++count;
    }

    return count;
}



int main() {
    char* input = load_file_to_string("6_input");
    size_t size = strlen(input);
    printf("Loaded string with size = %lu.\n", size);
    size = 0;    
    char** input_split = split_by_character(input, '\n', &size);
    printf("Num of lines = %lu.\n", size);

    /*
        1. find the biggest number in the input so I know how many IDS there are
        2. create a list[ids count][NC] where each row corresponds to id and cols to it's neighbors,
            where NC = 4, because maximal number of neighbors is 4. Thankfully, the ID 0 is not present in the input probably so I can represent no more neighbors with zeroes 
        3. Create a list[ids count] that will represent the grid and start filling it:
            a) find id with two neighbors - this the corner
            b) put the neighbors of the corner into the grid and repeat:
                * put the neighbors which have three neighbors into the grid - build the edges to next two corners
            c) take left_corner +1 right 
                    left_corner +1 bottom 
                    add their "spolocny" neighbor into the grid
                take left_corner +2 right
                    left_corner +1 bottom +1 right 
                    add their "spolocny neighbor into the grid"
            d) ...
    */
    // 1.
    unsigned long biggest_id = 0;
    unsigned long id = 0;
    char** dash_split = NULL;
    char** comma_split = NULL; 
    size_t splits = 0;
    for (size_t i = 0; i < size; ++i) {
        dash_split = split_by_character(input_split[i], '-', &splits);
        id = strtol(dash_split[0], NULL, 10);
        if (id > biggest_id) biggest_id = id;

        if (strstr(dash_split[1], ",") == NULL) {
            id = strtol(dash_split[1], NULL, 10);
            if (id > biggest_id) biggest_id = id;
        }
        
        comma_split = split_by_character(dash_split[1], ',', &splits);
        for (size_t j = 0; j < splits; ++j) {
            id = strtol(comma_split[j], NULL, 10);
            if (id > biggest_id) biggest_id = id;
        }
    }
    printf("Biggest id = %lu\n", biggest_id);


    // 2.
    unsigned long* lookup = calloc(biggest_id * MAX_NEIGHBORS, sizeof(*lookup));
    size_t lookup_size = biggest_id * MAX_NEIGHBORS;

    unsigned long id1, id2;
    for (size_t i = 0; i < size; ++i) {
        dash_split = split_by_character(input_split[i], '-', &splits);
        id1 = strtol(dash_split[0], NULL, 10);

        if (strstr(dash_split[1], ",") == NULL) {
            id2 = strtol(dash_split[1], NULL, 10);
            add_to_lookup(lookup, id1, id2);
            add_to_lookup(lookup, id2, id1);
        }
        
        // TODO: if I change split_by_character so if ',' not present it returns [original] I do not have to do this here
        comma_split = split_by_character(dash_split[1], ',', &splits);
        for (size_t j = 0; j < splits; ++j) {
            id2 = strtol(comma_split[j], NULL, 10);
            add_to_lookup(lookup, id1, id2);
            add_to_lookup(lookup, id2, id1);
        }
    }
    print_lookup(lookup, lookup_size);
    // after printing lookup I realized that they used id 2026 and did not use ids [1681, 2025], so I need to recount the number of ids (1680+1). 1681 = 41 * 41, which is possible.


    // 3.
    size_t ids_count = 1681;
    size_t ids_count_sqrt = 41;
    
    unsigned long grid[1681] = {0}; // ids_count
    unsigned long corner[3] = {0};
    get_corner_and_his_neighbors(corner, lookup, lookup_size);
    printf("Found corner id %lu with neighbors ids %lu %lu\n", corner[0], corner[1], corner[2]);
    grid[0] = corner[0];
    grid[1] = corner[1];
    grid[ids_count_sqrt+0] = corner[2];
    
    // create left and upper edges
    id = 0;
    unsigned long neighbors[4] = {0};
    unsigned long trash[4];
    size_t neighbors_count = 0;
    unsigned long neighbor_id = 0;
    size_t neighbor_i = 0;
    for (size_t i = 1; i < ids_count_sqrt-1; ++i) {
        // top edge
        // for id present at the top of the grid add to grid its neighbor who also has three (two in case of pre-last id in the row) neighbors
        id = grid[i];
        neighbors_count = get_neighbors(neighbors, lookup, id);
        printf("Pre idcko %lu som nasiel %lu neiborov: %lu, %lu, %lu, %lu.\n", id, neighbors_count, neighbors[0], neighbors[1], neighbors[2], neighbors[3]);
        for (neighbor_i = 0; neighbor_i < 4; ++neighbor_i) {
            neighbor_id = neighbors[neighbor_i];
            if (neighbor_id == grid[0] || neighbor_id == grid[i-1]) continue;
            printf("Checkujem neighbor id %lu\n", neighbor_id);

            if (i == ids_count_sqrt - 2) {
                if (get_neighbors(trash, lookup, neighbor_id) == 2) {
                    grid[i+1] = neighbor_id;
                    break;
                }
                continue;
            }
            
            if (neighbor_id != id && get_neighbors(trash, lookup, neighbor_id) == 3) {
                grid[i+1] = neighbor_id;
                break;
            }
        }
        puts("");


        // left edge
        id = grid[i*ids_count_sqrt];
        neighbors_count = get_neighbors(neighbors, lookup, id);
        printf("Pre idcko %lu som nasiel %lu neiborov: %lu, %lu, %lu, %lu.\n", id, neighbors_count, neighbors[0], neighbors[1], neighbors[2], neighbors[3]);
        for (neighbor_i = 0; neighbor_i < 4; ++neighbor_i) {
            neighbor_id = neighbors[neighbor_i];
            if (neighbor_id == grid[0] || neighbor_id == grid[(i-1)*ids_count_sqrt]) continue;
            printf("Checkujem neighbor id %lu\n", neighbor_id);

            // pre-last index
            if (i == ids_count_sqrt - 2) {
                printf("here\n");
                if (get_neighbors(trash, lookup, neighbor_id) == 2) {
                    grid[(i+1)*ids_count_sqrt] = neighbor_id;
                    break;
                }
                continue;
            }
            if (neighbor_id != id && get_neighbors(trash, lookup, neighbor_id) == 3) {
                printf("here2\n");
                grid[(i+1)*ids_count_sqrt] = neighbor_id;
                break;
            }
        }
    }
    print_grid(grid, ids_count_sqrt);  


    // okej teraz uz len budem brat horneho a laveho a toho co je pod nimi ziskam ako prienik ich neighborov, s tym, ze nemozem ratat toho co je nad nimi
    unsigned long id1_neighbors[4] = {0};
    unsigned long id2_neighbors[4] = {0};
    for (size_t top = 0; top < ids_count_sqrt-1; ++top) {
        for (size_t left = 0; left < ids_count_sqrt-1; ++left) {
            printf("cekujem indexy %lu a %lu\n", top     * ids_count_sqrt + (left+1), (top+1) * ids_count_sqrt + left);
            get_neighbors(id1_neighbors, lookup, grid[top     * ids_count_sqrt + (left+1)]);
            get_neighbors(id2_neighbors, lookup, grid[(top+1) * ids_count_sqrt + left]);

            for (size_t i = 0; i < 4; ++i) {
                for (size_t j = 0; j < 4; ++j) {
                    if (id1_neighbors[i] == id2_neighbors[j] && id1_neighbors[i] != grid[top*ids_count_sqrt + left]) {
                        grid[(top+1)*ids_count_sqrt + (left+1)] = id1_neighbors[i];
                        printf("nastavujem index %lu na %lu\n", (top+1)*ids_count_sqrt + (left+1), id1_neighbors[i]);
                        goto cont;
                    }
                }
            }
            cont:
        }
    }
    print_grid(grid, ids_count_sqrt); 
    printf("ID v strede = %lu.\n", grid[(ids_count_sqrt / 2) * ids_count_sqrt + (ids_count_sqrt / 2)]);


    // PART 2
    /*
    4--9--2
    |  |  |
    1--6--5
    |  |  |
    3--8--7

    1 - 11,20   R = 1, 0 -> 90 degrees right -> 0 0
    2 - 10,22   R = 0, 2 -> 90 degrees right -> 1 2
    3 - 12,20   R = 2, 0 -> 90 degrees right -> 1 0
    7 ?- 12,22

    The light with ID 1 - 47,30     R = 36, 27
    The light with ID 2 - 29,59     R = 7 9
    The light with ID 3 - 56,35     R = 31 36
    */

    unsigned long one_pos[2] = {0};
    unsigned long two_pos[2] = {0};
    unsigned long three_pos[2] = {0};
    unsigned long skrrr[2] = {0};
    for (size_t i = 0; i < 1681; ++i) {
        if (grid[i] == 1) {
            one_pos[0] = i % 41;
            one_pos[1] = i / 41;
        } else if (grid[i] == 2) {
            two_pos[0] = i % 41;
            two_pos[1] = i / 41;
        } else if (grid[i] == 3) {
            three_pos[0] = i % 41;
            three_pos[1] = i / 41;
        } else if (grid[i] == 2026) {
            skrrr[0] = i % 41;
            skrrr[1] = i / 41;
        }
    }
    printf("1 - %lu, %lu\n2 - %lu %lu\n3 - %lu %lu\n2026 - %lu %lu\n", one_pos[0], one_pos[1], two_pos[0], two_pos[1], three_pos[0], three_pos[1], skrrr[0], skrrr[1]);

    return 0;
}