#include "../include/allocator.h"

static Header free_list;
static Header *last = nullptr;

void *my_alloc(size_t n)
{
    if (n == 0)
        return nullptr;

  Header *cur, *prev;
  int nunits = 1 + (n + sizeof(Header) - 1) / sizeof(Header);
  if (!last)
  {
      free_list.next = last = &free_list;
      free_list.size = 0;
  }
  for(prev = last, cur = prev->next; ; prev = cur, cur = cur->next)
  {
      if(cur->size >= nunits)
      {
          if (cur->size == nunits)
          {
              prev->next = cur->next;
          }
          else
          {
              prev = cur;
              cur->size -= nunits;
              cur += cur->size;
              cur->size = nunits;

          }
          last = prev;
          return (void*)(cur + 1);
      }
      if(cur == last)
      {
          if( (last = morecore(nunits)) == nullptr)
          {
              return nullptr;
          }
      }
  }
}

Header *morecore(size_t nunits)
{
    const static size_t FACTOR = 4;
    void *p = mmap(NULL, nunits * FACTOR * sizeof(Header),  PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if(p == MAP_FAILED)
    {
        return nullptr;
    }
    Header *block = (Header*)p;
    block->size = nunits * FACTOR;
    block->next = nullptr;
    my_free(block + 1);
    return block;
}

void my_free(void *ptr) {
    if (!ptr) {
        return;
    }
    Header *block = (Header *)ptr - 1;
    for(Header *right = last->next, *left = last ;  ; left = right, right = right->next)
    {
        if((block >= left && block < left + left->size) ||(block >= right && block < right + right->size))
        {
            fprintf(stderr, "Double free detected: %p\n", block);
        }
        if(block > left ||( left >= right))
        {
            bool l_merge = ((left + left->size) == block);
            bool r_merge = ((block + block->size) == right);

            if(l_merge)
            {
                left->size += block->size;
            }
            if (r_merge)
            {
                if(l_merge)
                {
                    left->next = right->next;
                    left->size += right->size;
                }
                else
                {
                    left->next = block;
                    block->next = right->next;
                    right->next = nullptr;
                    block->size += right->size;
                    printf("R: %p %p\n", block +(block->size - right->size), right);
                }

            }

            if(!l_merge && !r_merge)
            {
                block->next = right;
                left->next = block;
            }
            return;
        }
    }
}

int free_cores()
{
    Header *p = last->next;
    while(p != last) {
        if ((p != &free_list) && munmap(p, p->size * sizeof(Header)) == -1) {
            return -1;
        }
        p = p->next;
    }
       return 0;
}

void print_debug() {
    Header *p = last;
    while(p) {
        printf("[ Block: %p | Size: %zu | Next: %p ]\n", p, p->size, p->next);
        p = p->next;
        if (p == last) {
            break;
        }
    }
}
