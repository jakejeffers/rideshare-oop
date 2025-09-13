Object subclass: Ride [
    | rideID pickupLocation dropoffLocation distance |
    Ride class >> id: anID pickup: aPick drop: aDrop dist: aDist [
        ^ self new
            initId: anID pickup: aPick drop: aDrop dist: aDist;
            yourself
    ]
    initId: anID pickup: aPick drop: aDrop dist: aDist [
        rideID := anID.
        pickupLocation := aPick.
        dropoffLocation := aDrop.
        distance := aDist.
    ]
    fare [ self subclassResponsibility. ]
    type [ self subclassResponsibility. ]
    rideDetails [
        ^ 'Ride[', self type, '] { id=', rideID,
           ', from="', pickupLocation, '"',
           ', to="', dropoffLocation, '"',
           ', distance=', distance printString, ' mi',
           ', fare=$', self fare printString, ' }'
    ]
    distance [ ^ distance ]
]

Ride subclass: StandardRide [
    fare [ ^ 2.0 + (1.75 * self distance) ]
    type [ ^ 'Standard' ]
]

Ride subclass: PremiumRide [
    fare [
        | f |
        f := 3.5 + (3.0 * self distance).
        ^ f < 10.0 ifTrue: [ 10.0 ] ifFalse: [ f ].
    ]
    type [ ^ 'Premium' ]
]

Object subclass: Driver [
    | driverID name rating assignedRides |
    Driver class >> id: anID name: aName rating: aRating [
        ^ self new initId: anID name: aName rating: aRating; yourself
    ]
    initId: anID name: aName rating: aRating [
        driverID := anID.
        name := aName.
        rating := aRating.
        assignedRides := OrderedCollection new.
    ]
    addRide: aRide [ assignedRides add: aRide. ]
    getDriverInfo [
        | total |
        total := 0.
        assignedRides do: [ :r | total := total + r fare ].
        ^ 'Driver { id=', driverID, ', name=', name,
          ', rating=', rating printString,
          ', ridesCompleted=', assignedRides size printString,
          ', earnings=$', total printString, ' }'
    ]
]

Object subclass: Rider [
    | riderID name requestedRides |
    Rider class >> id: anID name: aName [
        ^ self new initId: anID name: aName; yourself
    ]
    initId: anID name: aName [
        riderID := anID.
        name := aName.
        requestedRides := OrderedCollection new.
    ]
    requestRide: aRide [ requestedRides add: aRide. ]
    viewRides [
        Transcript show: 'Rider { id=', riderID, ', name=', name, ' } Ride History:'; cr.
        requestedRides do: [ :r |
            Transcript show: '  - ', r rideDetails; cr.
        ].
    ]
]

"=== Demo ==="
| rides d1 r1 |
rides := OrderedCollection new.
rides add: (StandardRide id: 'R001' pickup: 'Campus Center' drop: 'Science Hall' dist: 2.4).
rides add: (PremiumRide id: 'R002' pickup: 'Library' drop: 'Downtown' dist: 3.1).
rides add: (StandardRide id: 'R003' pickup: 'Gym' drop: 'Student Housing' dist: 0.9).
rides add: (PremiumRide id: 'R004' pickup: 'Airport' drop: 'Campus' dist: 18.0).

d1 := Driver id: 'D101' name: 'Alex Murphy' rating: 4.92.
r1 := Rider id: 'U777' name: 'Jacob Jeffers'.

rides do: [ :ride |
    d1 addRide: ride.
    r1 requestRide: ride.
].

Transcript show: '=== Polymorphic ride listing ==='; cr.
rides do: [ :ride | Transcript show: ride rideDetails; cr ].

Transcript cr; show: '=== Driver Info ==='; cr.
Transcript show: d1 getDriverInfo; cr.

Transcript cr; show: '=== Rider History ==='; cr.
r1 viewRides.

Smalltalk exit: 0
