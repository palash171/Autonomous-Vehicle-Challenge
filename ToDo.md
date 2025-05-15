# To Do List
Date: 13/05/25
## Test Prototype
- [X] Test prototype wheels move forward
- [ ] Test prototype wheels move backwards
- [ ] Test prototype wheels turn left
- [ ] Test prototype wheels turn right

## Test camera 
- [ ] Test image
- [ ] Test detect black left side of camera
    - [ ] Array values of inner_product are between -6 and -3
- [ ] Test detect black right side of camera
    - [ ] Array values of inner_product are between 3 and 6
- [ ] Test detect black center of camera
    - [ ] Array values of inner_product are between -2 and 2

## Test error correction with wheels
- [ ] Wheels adjust left when line error < 0 
- [ ] Wheels adjust right when line error > 0
- [ ] No over correction
    - [ ] adjust kp and kd for smooth corrections 

## optional test connection with gate
- [ ] Send message to server
- [ ] Recieve password from gate
- [ ] Send password to gate
- [ ] Gate opens